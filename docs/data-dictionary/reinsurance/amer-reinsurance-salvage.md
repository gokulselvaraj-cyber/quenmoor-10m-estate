# Amer Reinsurance Salvage

Underwriting authority limits apply to the amer reinsurance salvage; amounts above the limit go to a referral queue.
The nightly batch picks up open amer reinsurance salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| reinsurance ref | str | 12 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| currency code | code | 3 |
| sum insured | dec | 15 |

Owner: Underwriting team.
