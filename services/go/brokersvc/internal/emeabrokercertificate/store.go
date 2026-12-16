// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokercertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerCertificateByCertificateNo returns every emea broker certificate matching the certificate no.
func (s *Store) FindEmeaBrokerCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]EmeaBrokerCertificate, error) {
	const q = `SELECT certificate_no, broker_ref, surveyor_ref, rate_pct, insured_name, peril_code
		FROM qnm.emea_broker_certificate WHERE certificate_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCertificate
	for rows.Next() {
		var r EmeaBrokerCertificate
		if err := rows.Scan(&r.CertificateNo, &r.BrokerRef, &r.SurveyorRef, &r.RatePct, &r.InsuredName, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerCertificateWithinAppetite3 posts emea broker certificate for the claims handler queue.
func IsEmeaBrokerCertificateWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerCertificateByPerilCode returns every emea broker certificate matching the peril code.
func (s *Store) FindEmeaBrokerCertificateByPerilCode(ctx context.Context, perilCode string) ([]EmeaBrokerCertificate, error) {
	const q = `SELECT certificate_no, broker_ref, surveyor_ref, rate_pct, insured_name, peril_code
		FROM qnm.emea_broker_certificate WHERE peril_code = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCertificateByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCertificate
	for rows.Next() {
		var r EmeaBrokerCertificate
		if err := rows.Scan(&r.CertificateNo, &r.BrokerRef, &r.SurveyorRef, &r.RatePct, &r.InsuredName, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerCertificateByPerilCode2 returns every emea broker certificate matching the peril code.
func (s *Store) FindEmeaBrokerCertificateByPerilCode2(ctx context.Context, perilCode string) ([]EmeaBrokerCertificate, error) {
	const q = `SELECT certificate_no, broker_ref, surveyor_ref, rate_pct, insured_name, peril_code
		FROM qnm.emea_broker_certificate WHERE peril_code = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCertificateByPerilCode2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCertificate
	for rows.Next() {
		var r EmeaBrokerCertificate
		if err := rows.Scan(&r.CertificateNo, &r.BrokerRef, &r.SurveyorRef, &r.RatePct, &r.InsuredName, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerCertificateWithinLimit3 extracts emea broker certificate for the quarter-end accrual.
func IsEmeaBrokerCertificateWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaBrokerCertificateBySurveyorRef returns every emea broker certificate matching the surveyor ref.
func (s *Store) FindEmeaBrokerCertificateBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaBrokerCertificate, error) {
	const q = `SELECT certificate_no, broker_ref, surveyor_ref, rate_pct, insured_name, peril_code
		FROM qnm.emea_broker_certificate WHERE surveyor_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCertificateBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCertificate
	for rows.Next() {
		var r EmeaBrokerCertificate
		if err := rows.Scan(&r.CertificateNo, &r.BrokerRef, &r.SurveyorRef, &r.RatePct, &r.InsuredName, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerCertificateByInsuredName returns every emea broker certificate matching the insured name.
func (s *Store) FindEmeaBrokerCertificateByInsuredName(ctx context.Context, insuredName string) ([]EmeaBrokerCertificate, error) {
	const q = `SELECT certificate_no, broker_ref, surveyor_ref, rate_pct, insured_name, peril_code
		FROM qnm.emea_broker_certificate WHERE insured_name = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCertificateByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCertificate
	for rows.Next() {
		var r EmeaBrokerCertificate
		if err := rows.Scan(&r.CertificateNo, &r.BrokerRef, &r.SurveyorRef, &r.RatePct, &r.InsuredName, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerCertificateByReserveAmount returns every emea broker certificate matching the reserve amount.
func (s *Store) FindEmeaBrokerCertificateByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaBrokerCertificate, error) {
	const q = `SELECT certificate_no, broker_ref, surveyor_ref, rate_pct, insured_name, peril_code
		FROM qnm.emea_broker_certificate WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCertificateByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCertificate
	for rows.Next() {
		var r EmeaBrokerCertificate
		if err := rows.Scan(&r.CertificateNo, &r.BrokerRef, &r.SurveyorRef, &r.RatePct, &r.InsuredName, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerCertificateByTreatyRef returns every emea broker certificate matching the treaty ref.
func (s *Store) FindEmeaBrokerCertificateByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaBrokerCertificate, error) {
	const q = `SELECT certificate_no, broker_ref, surveyor_ref, rate_pct, insured_name, peril_code
		FROM qnm.emea_broker_certificate WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCertificateByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCertificate
	for rows.Next() {
		var r EmeaBrokerCertificate
		if err := rows.Scan(&r.CertificateNo, &r.BrokerRef, &r.SurveyorRef, &r.RatePct, &r.InsuredName, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

