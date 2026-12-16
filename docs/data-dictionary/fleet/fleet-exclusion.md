# Fleet Exclusion

Finance reconciles the fleet exclusion totals against the ledger at the end of each period.
Every change to a fleet exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| fleet ref | str | 12 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| lien flag | bool | 1 |
| created by | str | 12 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| container count | int | 5 |

Owner: Underwriting team.
