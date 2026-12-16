# Gulf1Broker Insured

The nightly batch picks up open gulf1broker insured records and carries them into the bordereau extract.
Every change to a gulf1broker insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| broker ref | str | 16 |
| country code | code | 2 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| priority | int | 3 |
| cargo class | code | 4 |
| container count | int | 5 |
| lien flag | bool | 1 |

Owner: Finance team.
