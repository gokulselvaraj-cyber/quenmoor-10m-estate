# Apac Project Rate

Underwriting authority limits apply to the apac project rate; amounts above the limit go to a referral queue.
The nightly batch picks up open apac project rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| project ref | str | 12 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| status code | code | 3 |
| container count | int | 5 |

Owner: Underwriting team.
