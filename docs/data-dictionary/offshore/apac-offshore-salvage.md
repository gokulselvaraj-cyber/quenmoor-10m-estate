# Apac Offshore Salvage

The nightly batch picks up open apac offshore salvage records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac offshore salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| offshore ref | str | 10 |
| created by | str | 12 |
| currency code | code | 3 |
| vessel name | str | 40 |
| remarks | str | 120 |
| contact email | str | 80 |
| effective date | date | 8 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| treaty ref | str | 12 |

Owner: Claims team.
