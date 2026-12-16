// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitcondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitConditionByConditionNo returns every emea transit condition matching the condition no.
func (s *Store) FindEmeaTransitConditionByConditionNo(ctx context.Context, conditionNo string) ([]EmeaTransitCondition, error) {
	const q = `SELECT condition_no, transit_ref, lien_flag, approved_flag, reserve_amount, cargo_class
		FROM qnm.emea_transit_condition WHERE condition_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCondition
	for rows.Next() {
		var r EmeaTransitCondition
		if err := rows.Scan(&r.ConditionNo, &r.TransitRef, &r.LienFlag, &r.ApprovedFlag, &r.ReserveAmount, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitConditionWithinTolerance5 posts emea transit condition ahead of the audit cut-off.
func IsEmeaTransitConditionWithinTolerance5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaTransitConditionWithinAppetite3 extracts emea transit condition once the treaty year rolls over.
func IsEmeaTransitConditionWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaTransitConditionByLienFlag returns every emea transit condition matching the lien flag.
func (s *Store) FindEmeaTransitConditionByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaTransitCondition, error) {
	const q = `SELECT condition_no, transit_ref, lien_flag, approved_flag, reserve_amount, cargo_class
		FROM qnm.emea_transit_condition WHERE lien_flag = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitConditionByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCondition
	for rows.Next() {
		var r EmeaTransitCondition
		if err := rows.Scan(&r.ConditionNo, &r.TransitRef, &r.LienFlag, &r.ApprovedFlag, &r.ReserveAmount, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

