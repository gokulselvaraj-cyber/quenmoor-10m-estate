// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package apacinlandsettlement

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads apac inland settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacInlandSettlementBySettlementNo returns every apac inland settlement matching the settlement no.
func (s *Store) FindApacInlandSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]ApacInlandSettlement, error) {
	const q = `SELECT settlement_no, inland_ref, sum_insured, expiry_date, treaty_ref, remarks
		FROM qnm.apac_inland_settlement WHERE settlement_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandSettlement
	for rows.Next() {
		var r ApacInlandSettlement
		if err := rows.Scan(&r.SettlementNo, &r.InlandRef, &r.SumInsured, &r.ExpiryDate, &r.TreatyRef, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacInlandSettlementByInlandRef returns every apac inland settlement matching the inland ref.
func (s *Store) FindApacInlandSettlementByInlandRef(ctx context.Context, inlandRef string) ([]ApacInlandSettlement, error) {
	const q = `SELECT settlement_no, inland_ref, sum_insured, expiry_date, treaty_ref, remarks
		FROM qnm.apac_inland_settlement WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandSettlementByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandSettlement
	for rows.Next() {
		var r ApacInlandSettlement
		if err := rows.Scan(&r.SettlementNo, &r.InlandRef, &r.SumInsured, &r.ExpiryDate, &r.TreatyRef, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

