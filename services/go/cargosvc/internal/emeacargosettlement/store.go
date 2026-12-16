// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargosettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoSettlementBySettlementNo returns every emea cargo settlement matching the settlement no.
func (s *Store) FindEmeaCargoSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]EmeaCargoSettlement, error) {
	const q = `SELECT settlement_no, cargo_ref, gross_weight_kg, expiry_date, cancelled_flag, status_code
		FROM qnm.emea_cargo_settlement WHERE settlement_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoSettlement
	for rows.Next() {
		var r EmeaCargoSettlement
		if err := rows.Scan(&r.SettlementNo, &r.CargoRef, &r.GrossWeightKg, &r.ExpiryDate, &r.CancelledFlag, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoSettlementWithinTolerance approves emea cargo settlement when the surveyor report arrives.
func IsEmeaCargoSettlementWithinTolerance(amount float64, ceiling float64) bool {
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

