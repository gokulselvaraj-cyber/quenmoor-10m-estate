# Apac Hull Carrier

The nightly batch picks up open apac hull carrier records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac hull carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| hull ref | str | 12 |
| country code | code | 2 |
| status code | code | 3 |
| created by | str | 12 |
| cargo class | code | 4 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| container count | int | 5 |
| effective date | date | 8 |
| vessel name | str | 40 |
| priority | int | 3 |
| insured name | str | 60 |

Owner: Claims team.
