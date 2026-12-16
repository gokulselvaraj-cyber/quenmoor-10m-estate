# Gulf Marine Recovery

The nightly batch picks up open gulf marine recovery records and carries them into the bordereau extract.
Finance reconciles the gulf marine recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| marine ref | str | 12 |
| quantity | int | 9 |
| peril code | code | 4 |
| vessel name | str | 40 |
| effective date | date | 8 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| insured name | str | 60 |

Owner: Underwriting team.
