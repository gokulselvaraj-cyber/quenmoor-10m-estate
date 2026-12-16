// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoremanifest

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads offshore manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreManifestByManifestNo returns every offshore manifest matching the manifest no.
func (s *Store) FindOffshoreManifestByManifestNo(ctx context.Context, manifestNo string) ([]OffshoreManifest, error) {
	const q = `SELECT manifest_no, offshore_ref, surveyor_ref, lien_flag, gross_amount, status_code
		FROM qnm.offshore_manifest WHERE manifest_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreManifest
	for rows.Next() {
		var r OffshoreManifest
		if err := rows.Scan(&r.ManifestNo, &r.OffshoreRef, &r.SurveyorRef, &r.LienFlag, &r.GrossAmount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreManifestByOffshoreRef returns every offshore manifest matching the offshore ref.
func (s *Store) FindOffshoreManifestByOffshoreRef(ctx context.Context, offshoreRef string) ([]OffshoreManifest, error) {
	const q = `SELECT manifest_no, offshore_ref, surveyor_ref, lien_flag, gross_amount, status_code
		FROM qnm.offshore_manifest WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, offshoreRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreManifestByOffshoreRef: %w", err)
	}
	defer rows.Close()
	var out []OffshoreManifest
	for rows.Next() {
		var r OffshoreManifest
		if err := rows.Scan(&r.ManifestNo, &r.OffshoreRef, &r.SurveyorRef, &r.LienFlag, &r.GrossAmount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreManifestByNetAmount returns every offshore manifest matching the net amount.
func (s *Store) FindOffshoreManifestByNetAmount(ctx context.Context, netAmount float64) ([]OffshoreManifest, error) {
	const q = `SELECT manifest_no, offshore_ref, surveyor_ref, lien_flag, gross_amount, status_code
		FROM qnm.offshore_manifest WHERE net_amount = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreManifestByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreManifest
	for rows.Next() {
		var r OffshoreManifest
		if err := rows.Scan(&r.ManifestNo, &r.OffshoreRef, &r.SurveyorRef, &r.LienFlag, &r.GrossAmount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreManifestByOffshoreRef2 returns every offshore manifest matching the offshore ref.
func (s *Store) FindOffshoreManifestByOffshoreRef2(ctx context.Context, offshoreRef string) ([]OffshoreManifest, error) {
	const q = `SELECT manifest_no, offshore_ref, surveyor_ref, lien_flag, gross_amount, status_code
		FROM qnm.offshore_manifest WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, offshoreRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreManifestByOffshoreRef2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreManifest
	for rows.Next() {
		var r OffshoreManifest
		if err := rows.Scan(&r.ManifestNo, &r.OffshoreRef, &r.SurveyorRef, &r.LienFlag, &r.GrossAmount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreManifestByGrossWeightKg returns every offshore manifest matching the gross weight kg.
func (s *Store) FindOffshoreManifestByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]OffshoreManifest, error) {
	const q = `SELECT manifest_no, offshore_ref, surveyor_ref, lien_flag, gross_amount, status_code
		FROM qnm.offshore_manifest WHERE gross_weight_kg = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreManifestByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []OffshoreManifest
	for rows.Next() {
		var r OffshoreManifest
		if err := rows.Scan(&r.ManifestNo, &r.OffshoreRef, &r.SurveyorRef, &r.LienFlag, &r.GrossAmount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

