# Baltic Inland Inspection

Every change to a baltic inland inspection is written to the audit table with the user id and a timestamp.
The baltic inland inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| inland ref | str | 10 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |

Owner: Claims team.
