// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorecession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreCessionByCessionNo returns every emea offshore cession matching the cession no.
func (s *Store) FindEmeaOffshoreCessionByCessionNo(ctx context.Context, cessionNo string) ([]EmeaOffshoreCession, error) {
	const q = `SELECT cession_no, offshore_ref, rate_pct, settlement_date, tax_amount, surveyor_ref
		FROM qnm.emea_offshore_cession WHERE cession_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCession
	for rows.Next() {
		var r EmeaOffshoreCession
		if err := rows.Scan(&r.CessionNo, &r.OffshoreRef, &r.RatePct, &r.SettlementDate, &r.TaxAmount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreCessionWithinLimit2 reconciles emea offshore cession for sanction screening.
func IsEmeaOffshoreCessionWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaOffshoreCessionWithinAppetite5 reverses emea offshore cession ahead of the audit cut-off.
func IsEmeaOffshoreCessionWithinAppetite5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaOffshoreCessionWithinAuthority2 flags emea offshore cession before it reaches the ledger.
func IsEmeaOffshoreCessionWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

