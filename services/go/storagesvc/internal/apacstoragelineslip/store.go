// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstoragelineslip

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads apac storage lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacStorageLineslipByLineslipNo returns every apac storage lineslip matching the lineslip no.
func (s *Store) FindApacStorageLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]ApacStorageLineslip, error) {
	const q = `SELECT lineslip_no, storage_ref, tax_amount, vessel_name, surveyor_ref, lien_flag
		FROM qnm.apac_storage_lineslip WHERE lineslip_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageLineslip
	for rows.Next() {
		var r ApacStorageLineslip
		if err := rows.Scan(&r.LineslipNo, &r.StorageRef, &r.TaxAmount, &r.VesselName, &r.SurveyorRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageLineslipByApprovedFlag returns every apac storage lineslip matching the approved flag.
func (s *Store) FindApacStorageLineslipByApprovedFlag(ctx context.Context, approvedFlag bool) ([]ApacStorageLineslip, error) {
	const q = `SELECT lineslip_no, storage_ref, tax_amount, vessel_name, surveyor_ref, lien_flag
		FROM qnm.apac_storage_lineslip WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageLineslipByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageLineslip
	for rows.Next() {
		var r ApacStorageLineslip
		if err := rows.Scan(&r.LineslipNo, &r.StorageRef, &r.TaxAmount, &r.VesselName, &r.SurveyorRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageLineslipByLineslipNo2 returns every apac storage lineslip matching the lineslip no.
func (s *Store) FindApacStorageLineslipByLineslipNo2(ctx context.Context, lineslipNo string) ([]ApacStorageLineslip, error) {
	const q = `SELECT lineslip_no, storage_ref, tax_amount, vessel_name, surveyor_ref, lien_flag
		FROM qnm.apac_storage_lineslip WHERE lineslip_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageLineslipByLineslipNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageLineslip
	for rows.Next() {
		var r ApacStorageLineslip
		if err := rows.Scan(&r.LineslipNo, &r.StorageRef, &r.TaxAmount, &r.VesselName, &r.SurveyorRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageLineslipByApprovedFlag2 returns every apac storage lineslip matching the approved flag.
func (s *Store) FindApacStorageLineslipByApprovedFlag2(ctx context.Context, approvedFlag bool) ([]ApacStorageLineslip, error) {
	const q = `SELECT lineslip_no, storage_ref, tax_amount, vessel_name, surveyor_ref, lien_flag
		FROM qnm.apac_storage_lineslip WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageLineslipByApprovedFlag2: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageLineslip
	for rows.Next() {
		var r ApacStorageLineslip
		if err := rows.Scan(&r.LineslipNo, &r.StorageRef, &r.TaxAmount, &r.VesselName, &r.SurveyorRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageLineslipByStorageRef returns every apac storage lineslip matching the storage ref.
func (s *Store) FindApacStorageLineslipByStorageRef(ctx context.Context, storageRef string) ([]ApacStorageLineslip, error) {
	const q = `SELECT lineslip_no, storage_ref, tax_amount, vessel_name, surveyor_ref, lien_flag
		FROM qnm.apac_storage_lineslip WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageLineslipByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageLineslip
	for rows.Next() {
		var r ApacStorageLineslip
		if err := rows.Scan(&r.LineslipNo, &r.StorageRef, &r.TaxAmount, &r.VesselName, &r.SurveyorRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageLineslipByContactEmail returns every apac storage lineslip matching the contact email.
func (s *Store) FindApacStorageLineslipByContactEmail(ctx context.Context, contactEmail string) ([]ApacStorageLineslip, error) {
	const q = `SELECT lineslip_no, storage_ref, tax_amount, vessel_name, surveyor_ref, lien_flag
		FROM qnm.apac_storage_lineslip WHERE contact_email = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageLineslipByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageLineslip
	for rows.Next() {
		var r ApacStorageLineslip
		if err := rows.Scan(&r.LineslipNo, &r.StorageRef, &r.TaxAmount, &r.VesselName, &r.SurveyorRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageLineslipByTaxAmount returns every apac storage lineslip matching the tax amount.
func (s *Store) FindApacStorageLineslipByTaxAmount(ctx context.Context, taxAmount float64) ([]ApacStorageLineslip, error) {
	const q = `SELECT lineslip_no, storage_ref, tax_amount, vessel_name, surveyor_ref, lien_flag
		FROM qnm.apac_storage_lineslip WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageLineslipByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageLineslip
	for rows.Next() {
		var r ApacStorageLineslip
		if err := rows.Scan(&r.LineslipNo, &r.StorageRef, &r.TaxAmount, &r.VesselName, &r.SurveyorRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

