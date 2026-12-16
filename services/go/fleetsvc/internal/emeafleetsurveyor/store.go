// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetsurveyor

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea fleet surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetSurveyorBySurveyorNo returns every emea fleet surveyor matching the surveyor no.
func (s *Store) FindEmeaFleetSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]EmeaFleetSurveyor, error) {
	const q = `SELECT surveyor_no, fleet_ref, broker_ref, container_count, net_amount, lien_flag
		FROM qnm.emea_fleet_surveyor WHERE surveyor_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetSurveyor
	for rows.Next() {
		var r EmeaFleetSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.FleetRef, &r.BrokerRef, &r.ContainerCount, &r.NetAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetSurveyorByLienFlag returns every emea fleet surveyor matching the lien flag.
func (s *Store) FindEmeaFleetSurveyorByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaFleetSurveyor, error) {
	const q = `SELECT surveyor_no, fleet_ref, broker_ref, container_count, net_amount, lien_flag
		FROM qnm.emea_fleet_surveyor WHERE lien_flag = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetSurveyorByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetSurveyor
	for rows.Next() {
		var r EmeaFleetSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.FleetRef, &r.BrokerRef, &r.ContainerCount, &r.NetAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetSurveyorByApprovedFlag returns every emea fleet surveyor matching the approved flag.
func (s *Store) FindEmeaFleetSurveyorByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaFleetSurveyor, error) {
	const q = `SELECT surveyor_no, fleet_ref, broker_ref, container_count, net_amount, lien_flag
		FROM qnm.emea_fleet_surveyor WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetSurveyorByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetSurveyor
	for rows.Next() {
		var r EmeaFleetSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.FleetRef, &r.BrokerRef, &r.ContainerCount, &r.NetAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetSurveyorBySurveyorNo2 returns every emea fleet surveyor matching the surveyor no.
func (s *Store) FindEmeaFleetSurveyorBySurveyorNo2(ctx context.Context, surveyorNo string) ([]EmeaFleetSurveyor, error) {
	const q = `SELECT surveyor_no, fleet_ref, broker_ref, container_count, net_amount, lien_flag
		FROM qnm.emea_fleet_surveyor WHERE surveyor_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetSurveyorBySurveyorNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetSurveyor
	for rows.Next() {
		var r EmeaFleetSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.FleetRef, &r.BrokerRef, &r.ContainerCount, &r.NetAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

