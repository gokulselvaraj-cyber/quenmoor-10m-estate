# Emea1Inland Recovery

The nightly batch picks up open emea1inland recovery records and carries them into the bordereau extract.
Finance reconciles the emea1inland recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| inland ref | str | 10 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| line count | int | 5 |
| insured name | str | 60 |
| created by | str | 12 |

Owner: Underwriting team.
