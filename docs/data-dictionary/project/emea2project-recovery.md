# Emea2Project Recovery

Every change to a emea2project recovery is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2project recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| project ref | str | 10 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| container count | int | 5 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| country code | code | 2 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| vessel name | str | 40 |

Owner: Reinsurance team.
