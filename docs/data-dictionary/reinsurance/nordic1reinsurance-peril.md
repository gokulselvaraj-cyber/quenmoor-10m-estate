# Nordic1Reinsurance Peril

Underwriting authority limits apply to the nordic1reinsurance peril; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1reinsurance peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| reinsurance ref | str | 12 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| country code | code | 2 |
| container count | int | 5 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| line count | int | 5 |
| port of loading | str | 5 |

Owner: Underwriting team.
