# Gulf1Reinsurance Insured

Underwriting authority limits apply to the gulf1reinsurance insured; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1reinsurance insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| reinsurance ref | str | 16 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| priority | int | 3 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| port of discharge | str | 5 |

Owner: Claims team.
