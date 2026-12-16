# Emea2Offshore Container

Every change to a emea2offshore container is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2offshore container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| offshore ref | str | 16 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| container count | int | 5 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Claims team.
