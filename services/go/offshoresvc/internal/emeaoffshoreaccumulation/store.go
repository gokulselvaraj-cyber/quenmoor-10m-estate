// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea offshore accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreAccumulationByAccumulationNo returns every emea offshore accumulation matching the accumulation no.
func (s *Store) FindEmeaOffshoreAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]EmeaOffshoreAccumulation, error) {
	const q = `SELECT accumulation_no, offshore_ref, lien_flag, quantity, approved_flag, insured_name
		FROM qnm.emea_offshore_accumulation WHERE accumulation_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreAccumulation
	for rows.Next() {
		var r EmeaOffshoreAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.OffshoreRef, &r.LienFlag, &r.Quantity, &r.ApprovedFlag, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreAccumulationBySettlementDate returns every emea offshore accumulation matching the settlement date.
func (s *Store) FindEmeaOffshoreAccumulationBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaOffshoreAccumulation, error) {
	const q = `SELECT accumulation_no, offshore_ref, lien_flag, quantity, approved_flag, insured_name
		FROM qnm.emea_offshore_accumulation WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreAccumulationBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreAccumulation
	for rows.Next() {
		var r EmeaOffshoreAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.OffshoreRef, &r.LienFlag, &r.Quantity, &r.ApprovedFlag, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreAccumulationByNetAmount returns every emea offshore accumulation matching the net amount.
func (s *Store) FindEmeaOffshoreAccumulationByNetAmount(ctx context.Context, netAmount float64) ([]EmeaOffshoreAccumulation, error) {
	const q = `SELECT accumulation_no, offshore_ref, lien_flag, quantity, approved_flag, insured_name
		FROM qnm.emea_offshore_accumulation WHERE net_amount = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreAccumulationByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreAccumulation
	for rows.Next() {
		var r EmeaOffshoreAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.OffshoreRef, &r.LienFlag, &r.Quantity, &r.ApprovedFlag, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreAccumulationWithinAppetite4 archives emea offshore accumulation for sanction screening.
func IsEmeaOffshoreAccumulationWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaOffshoreAccumulationWithinLimit5 archives emea offshore accumulation once the treaty year rolls over.
func IsEmeaOffshoreAccumulationWithinLimit5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaOffshoreAccumulationWithinAuthority5 loads emea offshore accumulation for sanction screening.
func IsEmeaOffshoreAccumulationWithinAuthority5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaOffshoreAccumulationWithinLimit6 loads emea offshore accumulation once the treaty year rolls over.
func IsEmeaOffshoreAccumulationWithinLimit6(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreAccumulationBySettlementDate2 returns every emea offshore accumulation matching the settlement date.
func (s *Store) FindEmeaOffshoreAccumulationBySettlementDate2(ctx context.Context, settlementDate time.Time) ([]EmeaOffshoreAccumulation, error) {
	const q = `SELECT accumulation_no, offshore_ref, lien_flag, quantity, approved_flag, insured_name
		FROM qnm.emea_offshore_accumulation WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreAccumulationBySettlementDate2: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreAccumulation
	for rows.Next() {
		var r EmeaOffshoreAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.OffshoreRef, &r.LienFlag, &r.Quantity, &r.ApprovedFlag, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

