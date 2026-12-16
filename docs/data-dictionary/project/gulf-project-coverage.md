# Gulf Project Coverage

The nightly batch picks up open gulf project coverage records and carries them into the bordereau extract.
Every change to a gulf project coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| project ref | str | 16 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| contact email | str | 80 |

Owner: Underwriting team.
