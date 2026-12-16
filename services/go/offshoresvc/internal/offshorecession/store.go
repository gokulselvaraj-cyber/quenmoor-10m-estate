// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorecession

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads offshore cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreCessionByCessionNo returns every offshore cession matching the cession no.
func (s *Store) FindOffshoreCessionByCessionNo(ctx context.Context, cessionNo string) ([]OffshoreCession, error) {
	const q = `SELECT cession_no, offshore_ref, voyage_ref, surveyor_ref, insured_name, gross_amount
		FROM qnm.offshore_cession WHERE cession_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCession
	for rows.Next() {
		var r OffshoreCession
		if err := rows.Scan(&r.CessionNo, &r.OffshoreRef, &r.VoyageRef, &r.SurveyorRef, &r.InsuredName, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreCessionByGrossWeightKg returns every offshore cession matching the gross weight kg.
func (s *Store) FindOffshoreCessionByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]OffshoreCession, error) {
	const q = `SELECT cession_no, offshore_ref, voyage_ref, surveyor_ref, insured_name, gross_amount
		FROM qnm.offshore_cession WHERE gross_weight_kg = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCessionByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCession
	for rows.Next() {
		var r OffshoreCession
		if err := rows.Scan(&r.CessionNo, &r.OffshoreRef, &r.VoyageRef, &r.SurveyorRef, &r.InsuredName, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreCessionBySurveyorRef returns every offshore cession matching the surveyor ref.
func (s *Store) FindOffshoreCessionBySurveyorRef(ctx context.Context, surveyorRef string) ([]OffshoreCession, error) {
	const q = `SELECT cession_no, offshore_ref, voyage_ref, surveyor_ref, insured_name, gross_amount
		FROM qnm.offshore_cession WHERE surveyor_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCessionBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCession
	for rows.Next() {
		var r OffshoreCession
		if err := rows.Scan(&r.CessionNo, &r.OffshoreRef, &r.VoyageRef, &r.SurveyorRef, &r.InsuredName, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

