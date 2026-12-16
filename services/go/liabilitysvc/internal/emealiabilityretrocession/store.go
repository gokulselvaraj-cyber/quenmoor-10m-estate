// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea liability retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityRetrocessionByRetrocessionNo returns every emea liability retrocession matching the retrocession no.
func (s *Store) FindEmeaLiabilityRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]EmeaLiabilityRetrocession, error) {
	const q = `SELECT retrocession_no, liability_ref, port_of_discharge, remarks, lien_flag, voyage_ref
		FROM qnm.emea_liability_retrocession WHERE retrocession_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRetrocession
	for rows.Next() {
		var r EmeaLiabilityRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.LiabilityRef, &r.PortOfDischarge, &r.Remarks, &r.LienFlag, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityRetrocessionWithinTolerance4 posts emea liability retrocession after the broker amends the slip.
func IsEmeaLiabilityRetrocessionWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityRetrocessionWithinAuthority4 archives emea liability retrocession after the broker amends the slip.
func IsEmeaLiabilityRetrocessionWithinAuthority4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaLiabilityRetrocessionByApprovedFlag returns every emea liability retrocession matching the approved flag.
func (s *Store) FindEmeaLiabilityRetrocessionByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaLiabilityRetrocession, error) {
	const q = `SELECT retrocession_no, liability_ref, port_of_discharge, remarks, lien_flag, voyage_ref
		FROM qnm.emea_liability_retrocession WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRetrocessionByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRetrocession
	for rows.Next() {
		var r EmeaLiabilityRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.LiabilityRef, &r.PortOfDischarge, &r.Remarks, &r.LienFlag, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityRetrocessionBySumInsured returns every emea liability retrocession matching the sum insured.
func (s *Store) FindEmeaLiabilityRetrocessionBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaLiabilityRetrocession, error) {
	const q = `SELECT retrocession_no, liability_ref, port_of_discharge, remarks, lien_flag, voyage_ref
		FROM qnm.emea_liability_retrocession WHERE sum_insured = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRetrocessionBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRetrocession
	for rows.Next() {
		var r EmeaLiabilityRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.LiabilityRef, &r.PortOfDischarge, &r.Remarks, &r.LienFlag, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityRetrocessionByVesselName returns every emea liability retrocession matching the vessel name.
func (s *Store) FindEmeaLiabilityRetrocessionByVesselName(ctx context.Context, vesselName string) ([]EmeaLiabilityRetrocession, error) {
	const q = `SELECT retrocession_no, liability_ref, port_of_discharge, remarks, lien_flag, voyage_ref
		FROM qnm.emea_liability_retrocession WHERE vessel_name = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRetrocessionByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRetrocession
	for rows.Next() {
		var r EmeaLiabilityRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.LiabilityRef, &r.PortOfDischarge, &r.Remarks, &r.LienFlag, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityRetrocessionByEffectiveDate returns every emea liability retrocession matching the effective date.
func (s *Store) FindEmeaLiabilityRetrocessionByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaLiabilityRetrocession, error) {
	const q = `SELECT retrocession_no, liability_ref, port_of_discharge, remarks, lien_flag, voyage_ref
		FROM qnm.emea_liability_retrocession WHERE effective_date = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRetrocessionByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRetrocession
	for rows.Next() {
		var r EmeaLiabilityRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.LiabilityRef, &r.PortOfDischarge, &r.Remarks, &r.LienFlag, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

