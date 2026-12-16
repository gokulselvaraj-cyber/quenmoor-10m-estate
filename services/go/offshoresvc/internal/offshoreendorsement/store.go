// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreendorsement

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads offshore endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreEndorsementByEndorsementNo returns every offshore endorsement matching the endorsement no.
func (s *Store) FindOffshoreEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]OffshoreEndorsement, error) {
	const q = `SELECT endorsement_no, offshore_ref, container_count, cargo_class, insured_name, cancelled_flag
		FROM qnm.offshore_endorsement WHERE endorsement_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreEndorsement
	for rows.Next() {
		var r OffshoreEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.OffshoreRef, &r.ContainerCount, &r.CargoClass, &r.InsuredName, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreEndorsementByReserveAmount returns every offshore endorsement matching the reserve amount.
func (s *Store) FindOffshoreEndorsementByReserveAmount(ctx context.Context, reserveAmount float64) ([]OffshoreEndorsement, error) {
	const q = `SELECT endorsement_no, offshore_ref, container_count, cargo_class, insured_name, cancelled_flag
		FROM qnm.offshore_endorsement WHERE reserve_amount = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreEndorsementByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreEndorsement
	for rows.Next() {
		var r OffshoreEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.OffshoreRef, &r.ContainerCount, &r.CargoClass, &r.InsuredName, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreEndorsementByApprovedFlag returns every offshore endorsement matching the approved flag.
func (s *Store) FindOffshoreEndorsementByApprovedFlag(ctx context.Context, approvedFlag bool) ([]OffshoreEndorsement, error) {
	const q = `SELECT endorsement_no, offshore_ref, container_count, cargo_class, insured_name, cancelled_flag
		FROM qnm.offshore_endorsement WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreEndorsementByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []OffshoreEndorsement
	for rows.Next() {
		var r OffshoreEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.OffshoreRef, &r.ContainerCount, &r.CargoClass, &r.InsuredName, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreEndorsementByOffshoreRef returns every offshore endorsement matching the offshore ref.
func (s *Store) FindOffshoreEndorsementByOffshoreRef(ctx context.Context, offshoreRef string) ([]OffshoreEndorsement, error) {
	const q = `SELECT endorsement_no, offshore_ref, container_count, cargo_class, insured_name, cancelled_flag
		FROM qnm.offshore_endorsement WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, offshoreRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreEndorsementByOffshoreRef: %w", err)
	}
	defer rows.Close()
	var out []OffshoreEndorsement
	for rows.Next() {
		var r OffshoreEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.OffshoreRef, &r.ContainerCount, &r.CargoClass, &r.InsuredName, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreEndorsementByApprovedFlag2 returns every offshore endorsement matching the approved flag.
func (s *Store) FindOffshoreEndorsementByApprovedFlag2(ctx context.Context, approvedFlag bool) ([]OffshoreEndorsement, error) {
	const q = `SELECT endorsement_no, offshore_ref, container_count, cargo_class, insured_name, cancelled_flag
		FROM qnm.offshore_endorsement WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreEndorsementByApprovedFlag2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreEndorsement
	for rows.Next() {
		var r OffshoreEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.OffshoreRef, &r.ContainerCount, &r.CargoClass, &r.InsuredName, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

