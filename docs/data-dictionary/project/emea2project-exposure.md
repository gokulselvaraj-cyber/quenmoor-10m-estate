# Emea2Project Exposure

Every change to a emea2project exposure is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2project exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| project ref | str | 12 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| expiry date | date | 8 |

Owner: Underwriting team.
