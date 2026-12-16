# Levant2Offshore Exposure

Every change to a levant2offshore exposure is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2offshore exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| offshore ref | str | 16 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| country code | code | 2 |
| container count | int | 5 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| contact email | str | 80 |
| tax amount | dec | 13 |

Owner: Claims team.
