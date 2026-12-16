// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityPerilByPerilNo returns every liability peril matching the peril no.
func (s *Store) FindLiabilityPerilByPerilNo(ctx context.Context, perilNo string) ([]LiabilityPeril, error) {
	const q = `SELECT peril_no, liability_ref, treaty_ref, contact_email, remarks, priority
		FROM qnm.liability_peril WHERE peril_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityPerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityPeril
	for rows.Next() {
		var r LiabilityPeril
		if err := rows.Scan(&r.PerilNo, &r.LiabilityRef, &r.TreatyRef, &r.ContactEmail, &r.Remarks, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityPerilByApprovedFlag returns every liability peril matching the approved flag.
func (s *Store) FindLiabilityPerilByApprovedFlag(ctx context.Context, approvedFlag bool) ([]LiabilityPeril, error) {
	const q = `SELECT peril_no, liability_ref, treaty_ref, contact_email, remarks, priority
		FROM qnm.liability_peril WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityPerilByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []LiabilityPeril
	for rows.Next() {
		var r LiabilityPeril
		if err := rows.Scan(&r.PerilNo, &r.LiabilityRef, &r.TreatyRef, &r.ContactEmail, &r.Remarks, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityPerilByPriority returns every liability peril matching the priority.
func (s *Store) FindLiabilityPerilByPriority(ctx context.Context, priority int) ([]LiabilityPeril, error) {
	const q = `SELECT peril_no, liability_ref, treaty_ref, contact_email, remarks, priority
		FROM qnm.liability_peril WHERE priority = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityPerilByPriority: %w", err)
	}
	defer rows.Close()
	var out []LiabilityPeril
	for rows.Next() {
		var r LiabilityPeril
		if err := rows.Scan(&r.PerilNo, &r.LiabilityRef, &r.TreatyRef, &r.ContactEmail, &r.Remarks, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityPerilWithinTolerance5 recalculates liability peril once the treaty year rolls over.
func IsLiabilityPerilWithinTolerance5(amount float64, ceiling float64) bool {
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

