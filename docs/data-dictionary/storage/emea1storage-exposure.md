# Emea1Storage Exposure

Underwriting authority limits apply to the emea1storage exposure; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1storage exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| storage ref | str | 12 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| created ts | ts | 26 |
| country code | code | 2 |
| lien flag | bool | 1 |
| status code | code | 3 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Operations team.
