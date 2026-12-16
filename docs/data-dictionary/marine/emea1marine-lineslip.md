# Emea1Marine Lineslip

Every change to a emea1marine lineslip is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea1marine lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| marine ref | str | 12 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| priority | int | 3 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |

Owner: Operations team.
