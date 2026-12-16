# Emea2Marine Inspection

Underwriting authority limits apply to the emea2marine inspection; amounts above the limit go to a referral queue.
The nightly batch picks up open emea2marine inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| marine ref | str | 10 |
| voyage ref | str | 16 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
