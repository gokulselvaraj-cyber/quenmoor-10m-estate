# Levant2Hull Salvage

The nightly batch picks up open levant2hull salvage records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2hull salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| hull ref | str | 16 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| container count | int | 5 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| approved flag | bool | 1 |
| vessel name | str | 40 |

Owner: Underwriting team.
