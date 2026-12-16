# Emea Storage Instalment

Finance reconciles the emea storage instalment totals against the ledger at the end of each period.
The nightly batch picks up open emea storage instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| storage ref | str | 10 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| priority | int | 3 |
| vessel name | str | 40 |
| created by | str | 12 |
| quantity | int | 9 |
| country code | code | 2 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| effective date | date | 8 |

Owner: Claims team.
