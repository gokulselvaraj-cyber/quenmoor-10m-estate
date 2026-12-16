      * ==================================================================
      * COPYBOOK : SALP07LX - IBERIA1PROJECT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALP07LX.
           05  SALP-REC-TYPE        PIC X(2).
           05  SALP-SALVAGE-NO            PIC X(12).
           05  SALP-PROJECT-REF           PIC X(10).
           05  SALP-UPDATED-TS            PIC X(26).
           05  SALP-CREATED-BY            PIC X(12).
           05  SALP-CREATED-TS            PIC X(26).
           05  SALP-LINE-COUNT            PIC S9(9) COMP.
           05  SALP-PERIL-CODE            PIC X(4).
           05  SALP-STATUS-CODE           PIC X(3).
           05  SALP-CURRENCY-CODE         PIC X(3).
           05  SALP-LIEN-FLAG             PIC X.
           05  SALP-PRIORITY              PIC S9(9) COMP.
           05  SALP-APPROVED-FLAG         PIC X.
           05  SALP-PORT-OF-LOADING       PIC X(5).
           05  SALP-FILLER          PIC X(37).
