// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagesurveyor

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads storage surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageSurveyorBySurveyorNo returns every storage surveyor matching the surveyor no.
func (s *Store) FindStorageSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]StorageSurveyor, error) {
	const q = `SELECT surveyor_no, storage_ref, net_amount, approved_flag, reserve_amount, container_count
		FROM qnm.storage_surveyor WHERE surveyor_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []StorageSurveyor
	for rows.Next() {
		var r StorageSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.StorageRef, &r.NetAmount, &r.ApprovedFlag, &r.ReserveAmount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageSurveyorByStorageRef returns every storage surveyor matching the storage ref.
func (s *Store) FindStorageSurveyorByStorageRef(ctx context.Context, storageRef string) ([]StorageSurveyor, error) {
	const q = `SELECT surveyor_no, storage_ref, net_amount, approved_flag, reserve_amount, container_count
		FROM qnm.storage_surveyor WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageSurveyorByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []StorageSurveyor
	for rows.Next() {
		var r StorageSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.StorageRef, &r.NetAmount, &r.ApprovedFlag, &r.ReserveAmount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

