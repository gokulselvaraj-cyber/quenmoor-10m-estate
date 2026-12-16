// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragereferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageReferralByReferralNo returns every emea storage referral matching the referral no.
func (s *Store) FindEmeaStorageReferralByReferralNo(ctx context.Context, referralNo string) ([]EmeaStorageReferral, error) {
	const q = `SELECT referral_no, storage_ref, port_of_loading, port_of_discharge, country_code, contact_email
		FROM qnm.emea_storage_referral WHERE referral_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageReferral
	for rows.Next() {
		var r EmeaStorageReferral
		if err := rows.Scan(&r.ReferralNo, &r.StorageRef, &r.PortOfLoading, &r.PortOfDischarge, &r.CountryCode, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageReferralByPriority returns every emea storage referral matching the priority.
func (s *Store) FindEmeaStorageReferralByPriority(ctx context.Context, priority int) ([]EmeaStorageReferral, error) {
	const q = `SELECT referral_no, storage_ref, port_of_loading, port_of_discharge, country_code, contact_email
		FROM qnm.emea_storage_referral WHERE priority = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageReferralByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageReferral
	for rows.Next() {
		var r EmeaStorageReferral
		if err := rows.Scan(&r.ReferralNo, &r.StorageRef, &r.PortOfLoading, &r.PortOfDischarge, &r.CountryCode, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageReferralByTreatyRef returns every emea storage referral matching the treaty ref.
func (s *Store) FindEmeaStorageReferralByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaStorageReferral, error) {
	const q = `SELECT referral_no, storage_ref, port_of_loading, port_of_discharge, country_code, contact_email
		FROM qnm.emea_storage_referral WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageReferralByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageReferral
	for rows.Next() {
		var r EmeaStorageReferral
		if err := rows.Scan(&r.ReferralNo, &r.StorageRef, &r.PortOfLoading, &r.PortOfDischarge, &r.CountryCode, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageReferralWithinAuthority2 recalculates emea storage referral when the vessel changes flag.
func IsEmeaStorageReferralWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageReferralWithinLimit4 enriches emea storage referral when the vessel changes flag.
func IsEmeaStorageReferralWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaStorageReferralWithinAppetite reverses emea storage referral before it reaches the ledger.
func IsEmeaStorageReferralWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaStorageReferralWithinAuthority3 screens emea storage referral after the broker amends the slip.
func IsEmeaStorageReferralWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaStorageReferralByPortOfDischarge returns every emea storage referral matching the port of discharge.
func (s *Store) FindEmeaStorageReferralByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaStorageReferral, error) {
	const q = `SELECT referral_no, storage_ref, port_of_loading, port_of_discharge, country_code, contact_email
		FROM qnm.emea_storage_referral WHERE port_of_discharge = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageReferralByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageReferral
	for rows.Next() {
		var r EmeaStorageReferral
		if err := rows.Scan(&r.ReferralNo, &r.StorageRef, &r.PortOfLoading, &r.PortOfDischarge, &r.CountryCode, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

