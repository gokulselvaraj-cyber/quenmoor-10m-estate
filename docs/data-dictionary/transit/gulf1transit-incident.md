# Gulf1Transit Incident

The nightly batch picks up open gulf1transit incident records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1transit incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| transit ref | str | 12 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| expiry date | date | 8 |
| currency code | code | 3 |
| created by | str | 12 |
| container count | int | 5 |
| status code | code | 3 |
| insured name | str | 60 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
