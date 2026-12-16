# Emea Project Treaty

The nightly batch picks up open emea project treaty records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea project treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| project ref | str | 16 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| line count | int | 5 |

Owner: Claims team.
