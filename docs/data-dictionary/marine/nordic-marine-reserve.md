# Nordic Marine Reserve

The nightly batch picks up open nordic marine reserve records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic marine reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| marine ref | str | 10 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| created by | str | 12 |
| status code | code | 3 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| settlement date | date | 8 |
| effective date | date | 8 |

Owner: Operations team.
