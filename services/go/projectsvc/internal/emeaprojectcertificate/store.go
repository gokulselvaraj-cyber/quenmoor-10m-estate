// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectcertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectCertificateByCertificateNo returns every emea project certificate matching the certificate no.
func (s *Store) FindEmeaProjectCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]EmeaProjectCertificate, error) {
	const q = `SELECT certificate_no, project_ref, treaty_ref, approved_flag, surveyor_ref, updated_ts
		FROM qnm.emea_project_certificate WHERE certificate_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCertificate
	for rows.Next() {
		var r EmeaProjectCertificate
		if err := rows.Scan(&r.CertificateNo, &r.ProjectRef, &r.TreatyRef, &r.ApprovedFlag, &r.SurveyorRef, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectCertificateWithinAuthority3 screens emea project certificate for the claims handler queue.
func IsEmeaProjectCertificateWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaProjectCertificateByCertificateNo2 returns every emea project certificate matching the certificate no.
func (s *Store) FindEmeaProjectCertificateByCertificateNo2(ctx context.Context, certificateNo string) ([]EmeaProjectCertificate, error) {
	const q = `SELECT certificate_no, project_ref, treaty_ref, approved_flag, surveyor_ref, updated_ts
		FROM qnm.emea_project_certificate WHERE certificate_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectCertificateByCertificateNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCertificate
	for rows.Next() {
		var r EmeaProjectCertificate
		if err := rows.Scan(&r.CertificateNo, &r.ProjectRef, &r.TreatyRef, &r.ApprovedFlag, &r.SurveyorRef, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectCertificateWithinTolerance recalculates emea project certificate when the vessel changes flag.
func IsEmeaProjectCertificateWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCertificateWithinAuthority4 reverses emea project certificate so finance can reconcile.
func IsEmeaProjectCertificateWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCertificateWithinAppetite2 reverses emea project certificate when the vessel changes flag.
func IsEmeaProjectCertificateWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCertificateWithinAuthority5 reconciles emea project certificate before it reaches the ledger.
func IsEmeaProjectCertificateWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaProjectCertificateBySurveyorRef returns every emea project certificate matching the surveyor ref.
func (s *Store) FindEmeaProjectCertificateBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaProjectCertificate, error) {
	const q = `SELECT certificate_no, project_ref, treaty_ref, approved_flag, surveyor_ref, updated_ts
		FROM qnm.emea_project_certificate WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectCertificateBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCertificate
	for rows.Next() {
		var r EmeaProjectCertificate
		if err := rows.Scan(&r.CertificateNo, &r.ProjectRef, &r.TreatyRef, &r.ApprovedFlag, &r.SurveyorRef, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

