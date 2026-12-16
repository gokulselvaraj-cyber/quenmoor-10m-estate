# Iberia Transit Certificate

Finance reconciles the iberia transit certificate totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia transit certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| transit ref | str | 16 |
| approved flag | bool | 1 |
| status code | code | 3 |
| vessel name | str | 40 |
| container count | int | 5 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| created by | str | 12 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
