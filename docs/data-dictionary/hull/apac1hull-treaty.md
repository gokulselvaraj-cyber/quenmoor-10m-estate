# Apac1Hull Treaty

Underwriting authority limits apply to the apac1hull treaty; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1hull treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| hull ref | str | 12 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| currency code | code | 3 |
| approved flag | bool | 1 |

Owner: Claims team.
