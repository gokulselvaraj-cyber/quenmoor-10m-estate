# Emea2Broker Depot

Underwriting authority limits apply to the emea2broker depot; amounts above the limit go to a referral queue.
The nightly batch picks up open emea2broker depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| broker ref | str | 12 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| status code | code | 3 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| cargo class | code | 4 |

Owner: Underwriting team.
