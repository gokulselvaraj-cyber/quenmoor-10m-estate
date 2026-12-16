# Gulf Reinsurance Bordereau

The nightly batch picks up open gulf reinsurance bordereau records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf reinsurance bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| reinsurance ref | str | 12 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
