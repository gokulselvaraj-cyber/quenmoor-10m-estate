# Amer Storage Depot

Underwriting authority limits apply to the amer storage depot; amounts above the limit go to a referral queue.
The nightly batch picks up open amer storage depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| storage ref | str | 12 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| peril code | code | 4 |
| created ts | ts | 26 |
| contact email | str | 80 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Claims team.
