# Emea2Reinsurance Invoice

Underwriting authority limits apply to the emea2reinsurance invoice; amounts above the limit go to a referral queue.
Every change to a emea2reinsurance invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| reinsurance ref | str | 16 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| port of loading | str | 5 |
| peril code | code | 4 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| broker ref | str | 14 |

Owner: Finance team.
