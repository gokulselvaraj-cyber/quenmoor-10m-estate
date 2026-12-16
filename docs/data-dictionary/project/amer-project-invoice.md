# Amer Project Invoice

Underwriting authority limits apply to the amer project invoice; amounts above the limit go to a referral queue.
Every change to a amer project invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| project ref | str | 10 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |

Owner: Finance team.
