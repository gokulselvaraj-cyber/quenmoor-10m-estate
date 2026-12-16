// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargosettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoSettlementBySettlementNo returns every cargo settlement matching the settlement no.
func (s *Store) FindCargoSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]CargoSettlement, error) {
	const q = `SELECT settlement_no, cargo_ref, sum_insured, voyage_ref, tax_amount, updated_ts
		FROM qnm.cargo_settlement WHERE settlement_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []CargoSettlement
	for rows.Next() {
		var r CargoSettlement
		if err := rows.Scan(&r.SettlementNo, &r.CargoRef, &r.SumInsured, &r.VoyageRef, &r.TaxAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoSettlementByTreatyRef returns every cargo settlement matching the treaty ref.
func (s *Store) FindCargoSettlementByTreatyRef(ctx context.Context, treatyRef string) ([]CargoSettlement, error) {
	const q = `SELECT settlement_no, cargo_ref, sum_insured, voyage_ref, tax_amount, updated_ts
		FROM qnm.cargo_settlement WHERE treaty_ref = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindCargoSettlementByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []CargoSettlement
	for rows.Next() {
		var r CargoSettlement
		if err := rows.Scan(&r.SettlementNo, &r.CargoRef, &r.SumInsured, &r.VoyageRef, &r.TaxAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoSettlementWithinLimit4 recalculates cargo settlement for the nightly close.
func IsCargoSettlementWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

