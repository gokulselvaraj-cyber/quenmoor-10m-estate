# Apac1Offshore Journal

The nightly batch picks up open apac1offshore journal records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1offshore journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| offshore ref | str | 16 |
| approved flag | bool | 1 |
| line count | int | 5 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| status code | code | 3 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| container count | int | 5 |

Owner: Claims team.
