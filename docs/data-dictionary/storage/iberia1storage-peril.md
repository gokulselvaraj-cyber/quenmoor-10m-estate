# Iberia1Storage Peril

Underwriting authority limits apply to the iberia1storage peril; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1storage peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| storage ref | str | 16 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| status code | code | 3 |

Owner: Claims team.
