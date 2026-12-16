# Gulf1Cargo Incident

Underwriting authority limits apply to the gulf1cargo incident; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1cargo incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| cargo ref | str | 12 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| lien flag | bool | 1 |

Owner: Operations team.
