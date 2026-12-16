# Iberia1Fleet Cancellation

Underwriting authority limits apply to the iberia1fleet cancellation; amounts above the limit go to a referral queue.
Every change to a iberia1fleet cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| fleet ref | str | 10 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| container count | int | 5 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
