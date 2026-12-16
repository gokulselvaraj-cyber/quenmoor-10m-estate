# Apac Project Renewal

Underwriting authority limits apply to the apac project renewal; amounts above the limit go to a referral queue.
Every change to a apac project renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| project ref | str | 10 |
| effective date | date | 8 |
| container count | int | 5 |
| priority | int | 3 |
| lien flag | bool | 1 |
| country code | code | 2 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| created by | str | 12 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |

Owner: Claims team.
