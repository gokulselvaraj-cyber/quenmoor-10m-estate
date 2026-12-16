# Emea Cargo Quote

The nightly batch picks up open emea cargo quote records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea cargo quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| cargo ref | str | 16 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| line count | int | 5 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| reserve amount | dec | 15 |

Owner: Claims team.
