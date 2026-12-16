# Levant2Marine Document

The levant2marine document is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2marine document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| marine ref | str | 10 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |

Owner: Claims team.
