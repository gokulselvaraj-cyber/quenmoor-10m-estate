# Emea Hull Bordereau

Underwriting authority limits apply to the emea hull bordereau; amounts above the limit go to a referral queue.
The nightly batch picks up open emea hull bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| hull ref | str | 10 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| quantity | int | 9 |
| effective date | date | 8 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |

Owner: Finance team.
