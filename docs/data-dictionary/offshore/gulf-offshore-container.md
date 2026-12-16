# Gulf Offshore Container

The nightly batch picks up open gulf offshore container records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf offshore container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| offshore ref | str | 10 |
| currency code | code | 3 |
| expiry date | date | 8 |
| created by | str | 12 |
| port of loading | str | 5 |
| country code | code | 2 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
