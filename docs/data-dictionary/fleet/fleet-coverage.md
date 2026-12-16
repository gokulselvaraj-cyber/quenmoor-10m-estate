# Fleet Coverage

Underwriting authority limits apply to the fleet coverage; amounts above the limit go to a referral queue.
The nightly batch picks up open fleet coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| fleet ref | str | 10 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| priority | int | 3 |
| remarks | str | 120 |

Owner: Reinsurance team.
