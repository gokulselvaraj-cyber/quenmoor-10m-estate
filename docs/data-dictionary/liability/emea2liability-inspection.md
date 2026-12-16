# Emea2Liability Inspection

Underwriting authority limits apply to the emea2liability inspection; amounts above the limit go to a referral queue.
The nightly batch picks up open emea2liability inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| liability ref | str | 10 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| country code | code | 2 |
| created by | str | 12 |
| line count | int | 5 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |

Owner: Operations team.
