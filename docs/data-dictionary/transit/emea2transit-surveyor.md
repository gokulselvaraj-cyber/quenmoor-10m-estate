# Emea2Transit Surveyor

Underwriting authority limits apply to the emea2transit surveyor; amounts above the limit go to a referral queue.
Every change to a emea2transit surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| transit ref | str | 10 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |

Owner: Underwriting team.
