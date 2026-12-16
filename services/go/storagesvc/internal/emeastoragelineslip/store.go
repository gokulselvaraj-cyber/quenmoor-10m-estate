// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragelineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageLineslipByLineslipNo returns every emea storage lineslip matching the lineslip no.
func (s *Store) FindEmeaStorageLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]EmeaStorageLineslip, error) {
	const q = `SELECT lineslip_no, storage_ref, broker_ref, deductible_amount, peril_code, insured_name
		FROM qnm.emea_storage_lineslip WHERE lineslip_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageLineslip
	for rows.Next() {
		var r EmeaStorageLineslip
		if err := rows.Scan(&r.LineslipNo, &r.StorageRef, &r.BrokerRef, &r.DeductibleAmount, &r.PerilCode, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageLineslipWithinLimit2 extracts emea storage lineslip once the treaty year rolls over.
func IsEmeaStorageLineslipWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaStorageLineslipWithinLimit3 loads emea storage lineslip for the monthly bordereau.
func IsEmeaStorageLineslipWithinLimit3(amount float64, ceiling float64) bool {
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

