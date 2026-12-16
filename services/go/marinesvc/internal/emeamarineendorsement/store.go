// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineEndorsementByEndorsementNo returns every emea marine endorsement matching the endorsement no.
func (s *Store) FindEmeaMarineEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]EmeaMarineEndorsement, error) {
	const q = `SELECT endorsement_no, marine_ref, treaty_ref, lien_flag, surveyor_ref, approved_flag
		FROM qnm.emea_marine_endorsement WHERE endorsement_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineEndorsement
	for rows.Next() {
		var r EmeaMarineEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.MarineRef, &r.TreatyRef, &r.LienFlag, &r.SurveyorRef, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineEndorsementWithinAppetite reconciles emea marine endorsement for sanction screening.
func IsEmeaMarineEndorsementWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaMarineEndorsementWithinAuthority3 reverses emea marine endorsement once the treaty year rolls over.
func IsEmeaMarineEndorsementWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaMarineEndorsementByVoyageRef returns every emea marine endorsement matching the voyage ref.
func (s *Store) FindEmeaMarineEndorsementByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaMarineEndorsement, error) {
	const q = `SELECT endorsement_no, marine_ref, treaty_ref, lien_flag, surveyor_ref, approved_flag
		FROM qnm.emea_marine_endorsement WHERE voyage_ref = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineEndorsementByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineEndorsement
	for rows.Next() {
		var r EmeaMarineEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.MarineRef, &r.TreatyRef, &r.LienFlag, &r.SurveyorRef, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineEndorsementWithinTolerance3 screens emea marine endorsement for sanction screening.
func IsEmeaMarineEndorsementWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaMarineEndorsementByLienFlag returns every emea marine endorsement matching the lien flag.
func (s *Store) FindEmeaMarineEndorsementByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaMarineEndorsement, error) {
	const q = `SELECT endorsement_no, marine_ref, treaty_ref, lien_flag, surveyor_ref, approved_flag
		FROM qnm.emea_marine_endorsement WHERE lien_flag = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineEndorsementByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineEndorsement
	for rows.Next() {
		var r EmeaMarineEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.MarineRef, &r.TreatyRef, &r.LienFlag, &r.SurveyorRef, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineEndorsementBySurveyorRef returns every emea marine endorsement matching the surveyor ref.
func (s *Store) FindEmeaMarineEndorsementBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaMarineEndorsement, error) {
	const q = `SELECT endorsement_no, marine_ref, treaty_ref, lien_flag, surveyor_ref, approved_flag
		FROM qnm.emea_marine_endorsement WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineEndorsementBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineEndorsement
	for rows.Next() {
		var r EmeaMarineEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.MarineRef, &r.TreatyRef, &r.LienFlag, &r.SurveyorRef, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

