# Amer Offshore Inspection

Underwriting authority limits apply to the amer offshore inspection; amounts above the limit go to a referral queue.
The nightly batch picks up open amer offshore inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| offshore ref | str | 12 |
| priority | int | 3 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| contact email | str | 80 |

Owner: Claims team.
