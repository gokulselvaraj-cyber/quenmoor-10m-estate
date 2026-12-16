# Emea1Transit Incident

The nightly batch picks up open emea1transit incident records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1transit incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| transit ref | str | 12 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| net amount | dec | 15 |

Owner: Reinsurance team.
