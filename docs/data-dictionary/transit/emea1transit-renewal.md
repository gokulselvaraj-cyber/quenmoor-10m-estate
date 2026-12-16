# Emea1Transit Renewal

Underwriting authority limits apply to the emea1transit renewal; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1transit renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| transit ref | str | 10 |
| remarks | str | 120 |
| quantity | int | 9 |
| container count | int | 5 |
| sum insured | dec | 15 |
| line count | int | 5 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Finance team.
