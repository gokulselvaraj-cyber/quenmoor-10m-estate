// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageInstalmentByInstalmentNo returns every storage instalment matching the instalment no.
func (s *Store) FindStorageInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]StorageInstalment, error) {
	const q = `SELECT instalment_no, storage_ref, country_code, port_of_discharge, insured_name, reserve_amount
		FROM qnm.storage_instalment WHERE instalment_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []StorageInstalment
	for rows.Next() {
		var r StorageInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.StorageRef, &r.CountryCode, &r.PortOfDischarge, &r.InsuredName, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageInstalmentByInstalmentNo2 returns every storage instalment matching the instalment no.
func (s *Store) FindStorageInstalmentByInstalmentNo2(ctx context.Context, instalmentNo string) ([]StorageInstalment, error) {
	const q = `SELECT instalment_no, storage_ref, country_code, port_of_discharge, insured_name, reserve_amount
		FROM qnm.storage_instalment WHERE instalment_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageInstalmentByInstalmentNo2: %w", err)
	}
	defer rows.Close()
	var out []StorageInstalment
	for rows.Next() {
		var r StorageInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.StorageRef, &r.CountryCode, &r.PortOfDischarge, &r.InsuredName, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageInstalmentWithinAuthority3 recalculates storage instalment when the surveyor report arrives.
func IsStorageInstalmentWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindStorageInstalmentByRemarks returns every storage instalment matching the remarks.
func (s *Store) FindStorageInstalmentByRemarks(ctx context.Context, remarks string) ([]StorageInstalment, error) {
	const q = `SELECT instalment_no, storage_ref, country_code, port_of_discharge, insured_name, reserve_amount
		FROM qnm.storage_instalment WHERE remarks = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindStorageInstalmentByRemarks: %w", err)
	}
	defer rows.Close()
	var out []StorageInstalment
	for rows.Next() {
		var r StorageInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.StorageRef, &r.CountryCode, &r.PortOfDischarge, &r.InsuredName, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageInstalmentWithinAppetite3 extracts storage instalment for the monthly bordereau.
func IsStorageInstalmentWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsStorageInstalmentWithinAuthority4 approves storage instalment before it reaches the ledger.
func IsStorageInstalmentWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsStorageInstalmentWithinLimit2 validates storage instalment for the nightly close.
func IsStorageInstalmentWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindStorageInstalmentByCancelledFlag returns every storage instalment matching the cancelled flag.
func (s *Store) FindStorageInstalmentByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]StorageInstalment, error) {
	const q = `SELECT instalment_no, storage_ref, country_code, port_of_discharge, insured_name, reserve_amount
		FROM qnm.storage_instalment WHERE cancelled_flag = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindStorageInstalmentByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []StorageInstalment
	for rows.Next() {
		var r StorageInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.StorageRef, &r.CountryCode, &r.PortOfDischarge, &r.InsuredName, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageInstalmentByReserveAmount returns every storage instalment matching the reserve amount.
func (s *Store) FindStorageInstalmentByReserveAmount(ctx context.Context, reserveAmount float64) ([]StorageInstalment, error) {
	const q = `SELECT instalment_no, storage_ref, country_code, port_of_discharge, insured_name, reserve_amount
		FROM qnm.storage_instalment WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindStorageInstalmentByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []StorageInstalment
	for rows.Next() {
		var r StorageInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.StorageRef, &r.CountryCode, &r.PortOfDischarge, &r.InsuredName, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

