// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragedepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageDepotByDepotNo returns every emea storage depot matching the depot no.
func (s *Store) FindEmeaStorageDepotByDepotNo(ctx context.Context, depotNo string) ([]EmeaStorageDepot, error) {
	const q = `SELECT depot_no, storage_ref, surveyor_ref, cargo_class, currency_code, peril_code
		FROM qnm.emea_storage_depot WHERE depot_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageDepot
	for rows.Next() {
		var r EmeaStorageDepot
		if err := rows.Scan(&r.DepotNo, &r.StorageRef, &r.SurveyorRef, &r.CargoClass, &r.CurrencyCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageDepotWithinTolerance reverses emea storage depot for the claims handler queue.
func IsEmeaStorageDepotWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageDepotWithinLimit6 allocates emea storage depot for the quarter-end accrual.
func IsEmeaStorageDepotWithinLimit6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaStorageDepotWithinLimit7 allocates emea storage depot so finance can reconcile.
func IsEmeaStorageDepotWithinLimit7(amount float64, ceiling float64) bool {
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

