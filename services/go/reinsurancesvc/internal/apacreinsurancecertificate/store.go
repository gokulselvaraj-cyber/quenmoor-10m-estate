// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsurancecertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac reinsurance certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacReinsuranceCertificateByCertificateNo returns every apac reinsurance certificate matching the certificate no.
func (s *Store) FindApacReinsuranceCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]ApacReinsuranceCertificate, error) {
	const q = `SELECT certificate_no, reinsurance_ref, sum_insured, surveyor_ref, contact_email, deductible_amount
		FROM qnm.apac_reinsurance_certificate WHERE certificate_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceCertificate
	for rows.Next() {
		var r ApacReinsuranceCertificate
		if err := rows.Scan(&r.CertificateNo, &r.ReinsuranceRef, &r.SumInsured, &r.SurveyorRef, &r.ContactEmail, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacReinsuranceCertificateWithinAuthority3 re-rates apac reinsurance certificate for the quarter-end accrual.
func IsApacReinsuranceCertificateWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindApacReinsuranceCertificateBySurveyorRef returns every apac reinsurance certificate matching the surveyor ref.
func (s *Store) FindApacReinsuranceCertificateBySurveyorRef(ctx context.Context, surveyorRef string) ([]ApacReinsuranceCertificate, error) {
	const q = `SELECT certificate_no, reinsurance_ref, sum_insured, surveyor_ref, contact_email, deductible_amount
		FROM qnm.apac_reinsurance_certificate WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceCertificateBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceCertificate
	for rows.Next() {
		var r ApacReinsuranceCertificate
		if err := rows.Scan(&r.CertificateNo, &r.ReinsuranceRef, &r.SumInsured, &r.SurveyorRef, &r.ContactEmail, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacReinsuranceCertificateWithinAppetite3 reverses apac reinsurance certificate when the surveyor report arrives.
func IsApacReinsuranceCertificateWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindApacReinsuranceCertificateByPortOfDischarge returns every apac reinsurance certificate matching the port of discharge.
func (s *Store) FindApacReinsuranceCertificateByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]ApacReinsuranceCertificate, error) {
	const q = `SELECT certificate_no, reinsurance_ref, sum_insured, surveyor_ref, contact_email, deductible_amount
		FROM qnm.apac_reinsurance_certificate WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceCertificateByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceCertificate
	for rows.Next() {
		var r ApacReinsuranceCertificate
		if err := rows.Scan(&r.CertificateNo, &r.ReinsuranceRef, &r.SumInsured, &r.SurveyorRef, &r.ContactEmail, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacReinsuranceCertificateByContactEmail returns every apac reinsurance certificate matching the contact email.
func (s *Store) FindApacReinsuranceCertificateByContactEmail(ctx context.Context, contactEmail string) ([]ApacReinsuranceCertificate, error) {
	const q = `SELECT certificate_no, reinsurance_ref, sum_insured, surveyor_ref, contact_email, deductible_amount
		FROM qnm.apac_reinsurance_certificate WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceCertificateByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceCertificate
	for rows.Next() {
		var r ApacReinsuranceCertificate
		if err := rows.Scan(&r.CertificateNo, &r.ReinsuranceRef, &r.SumInsured, &r.SurveyorRef, &r.ContactEmail, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

