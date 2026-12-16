# Emea2Reinsurance Carrier

The nightly batch picks up open emea2reinsurance carrier records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2reinsurance carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| reinsurance ref | str | 10 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| country code | code | 2 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
