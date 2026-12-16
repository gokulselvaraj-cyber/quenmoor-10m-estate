# Emea Offshore Accumulation

The nightly batch picks up open emea offshore accumulation records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea offshore accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| offshore ref | str | 12 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| net amount | dec | 15 |
| effective date | date | 8 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
