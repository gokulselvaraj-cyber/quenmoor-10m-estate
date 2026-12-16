// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorecertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreCertificateByCertificateNo returns every emea offshore certificate matching the certificate no.
func (s *Store) FindEmeaOffshoreCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]EmeaOffshoreCertificate, error) {
	const q = `SELECT certificate_no, offshore_ref, created_ts, status_code, lien_flag, line_count
		FROM qnm.emea_offshore_certificate WHERE certificate_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCertificate
	for rows.Next() {
		var r EmeaOffshoreCertificate
		if err := rows.Scan(&r.CertificateNo, &r.OffshoreRef, &r.CreatedTs, &r.StatusCode, &r.LienFlag, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreCertificateByLienFlag returns every emea offshore certificate matching the lien flag.
func (s *Store) FindEmeaOffshoreCertificateByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaOffshoreCertificate, error) {
	const q = `SELECT certificate_no, offshore_ref, created_ts, status_code, lien_flag, line_count
		FROM qnm.emea_offshore_certificate WHERE lien_flag = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCertificateByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCertificate
	for rows.Next() {
		var r EmeaOffshoreCertificate
		if err := rows.Scan(&r.CertificateNo, &r.OffshoreRef, &r.CreatedTs, &r.StatusCode, &r.LienFlag, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreCertificateWithinLimit posts emea offshore certificate once the treaty year rolls over.
func IsEmeaOffshoreCertificateWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCertificateWithinLimit2 reconciles emea offshore certificate when the vessel changes flag.
func IsEmeaOffshoreCertificateWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreCertificateByApprovedFlag returns every emea offshore certificate matching the approved flag.
func (s *Store) FindEmeaOffshoreCertificateByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaOffshoreCertificate, error) {
	const q = `SELECT certificate_no, offshore_ref, created_ts, status_code, lien_flag, line_count
		FROM qnm.emea_offshore_certificate WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCertificateByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCertificate
	for rows.Next() {
		var r EmeaOffshoreCertificate
		if err := rows.Scan(&r.CertificateNo, &r.OffshoreRef, &r.CreatedTs, &r.StatusCode, &r.LienFlag, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreCertificateByCertificateNo2 returns every emea offshore certificate matching the certificate no.
func (s *Store) FindEmeaOffshoreCertificateByCertificateNo2(ctx context.Context, certificateNo string) ([]EmeaOffshoreCertificate, error) {
	const q = `SELECT certificate_no, offshore_ref, created_ts, status_code, lien_flag, line_count
		FROM qnm.emea_offshore_certificate WHERE certificate_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCertificateByCertificateNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCertificate
	for rows.Next() {
		var r EmeaOffshoreCertificate
		if err := rows.Scan(&r.CertificateNo, &r.OffshoreRef, &r.CreatedTs, &r.StatusCode, &r.LienFlag, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreCertificateByVesselName returns every emea offshore certificate matching the vessel name.
func (s *Store) FindEmeaOffshoreCertificateByVesselName(ctx context.Context, vesselName string) ([]EmeaOffshoreCertificate, error) {
	const q = `SELECT certificate_no, offshore_ref, created_ts, status_code, lien_flag, line_count
		FROM qnm.emea_offshore_certificate WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCertificateByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCertificate
	for rows.Next() {
		var r EmeaOffshoreCertificate
		if err := rows.Scan(&r.CertificateNo, &r.OffshoreRef, &r.CreatedTs, &r.StatusCode, &r.LienFlag, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

