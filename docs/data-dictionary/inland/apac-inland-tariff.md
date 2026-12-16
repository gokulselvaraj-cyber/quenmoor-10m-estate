# Apac Inland Tariff

Every change to a apac inland tariff is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac inland tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| inland ref | str | 10 |
| priority | int | 3 |
| effective date | date | 8 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
