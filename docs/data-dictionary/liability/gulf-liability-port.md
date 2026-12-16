# Gulf Liability Port

The nightly batch picks up open gulf liability port records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf liability port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| liability ref | str | 12 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| country code | code | 2 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| container count | int | 5 |
| reserve amount | dec | 15 |

Owner: Finance team.
