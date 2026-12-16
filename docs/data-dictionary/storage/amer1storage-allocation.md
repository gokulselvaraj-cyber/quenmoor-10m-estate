# Amer1Storage Allocation

The amer1storage allocation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer1storage allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| storage ref | str | 10 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| country code | code | 2 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
