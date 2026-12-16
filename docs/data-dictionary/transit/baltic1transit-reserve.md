# Baltic1Transit Reserve

Underwriting authority limits apply to the baltic1transit reserve; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1transit reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| transit ref | str | 10 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| priority | int | 3 |
| country code | code | 2 |
| remarks | str | 120 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| peril code | code | 4 |

Owner: Reinsurance team.
