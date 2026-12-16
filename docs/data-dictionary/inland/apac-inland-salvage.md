# Apac Inland Salvage

Every change to a apac inland salvage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac inland salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| inland ref | str | 16 |
| port of loading | str | 5 |
| status code | code | 3 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| treaty ref | str | 12 |

Owner: Claims team.
