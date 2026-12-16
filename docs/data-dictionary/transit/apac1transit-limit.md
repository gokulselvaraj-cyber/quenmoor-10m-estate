# Apac1Transit Limit

Finance reconciles the apac1transit limit totals against the ledger at the end of each period.
The nightly batch picks up open apac1transit limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| transit ref | str | 16 |
| effective date | date | 8 |
| country code | code | 2 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| created by | str | 12 |
| contact email | str | 80 |
| vessel name | str | 40 |

Owner: Claims team.
