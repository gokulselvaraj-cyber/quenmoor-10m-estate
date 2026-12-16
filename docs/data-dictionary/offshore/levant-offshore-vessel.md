# Levant Offshore Vessel

Underwriting authority limits apply to the levant offshore vessel; amounts above the limit go to a referral queue.
Every change to a levant offshore vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| offshore ref | str | 16 |
| country code | code | 2 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| created by | str | 12 |
| sum insured | dec | 15 |
| settlement date | date | 8 |

Owner: Claims team.
