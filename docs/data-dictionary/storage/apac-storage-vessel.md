# Apac Storage Vessel

The nightly batch picks up open apac storage vessel records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac storage vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| storage ref | str | 12 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |

Owner: Claims team.
