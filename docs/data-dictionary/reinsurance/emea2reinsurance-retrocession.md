# Emea2Reinsurance Retrocession

Underwriting authority limits apply to the emea2reinsurance retrocession; amounts above the limit go to a referral queue.
The nightly batch picks up open emea2reinsurance retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| reinsurance ref | str | 10 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| status code | code | 3 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| cargo class | code | 4 |

Owner: Underwriting team.
