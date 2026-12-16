# Emea1Offshore Route

Finance reconciles the emea1offshore route totals against the ledger at the end of each period.
The nightly batch picks up open emea1offshore route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| offshore ref | str | 16 |
| remarks | str | 120 |
| container count | int | 5 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| status code | code | 3 |
| effective date | date | 8 |
| quantity | int | 9 |
| updated ts | ts | 26 |

Owner: Underwriting team.
