# Levant2Storage Treaty

The levant2storage treaty is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2storage treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| storage ref | str | 16 |
| contact email | str | 80 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| line count | int | 5 |
| cargo class | code | 4 |
| net amount | dec | 15 |

Owner: Operations team.
