      * ==================================================================
      * COPYBOOK : SALH07F9 - IBERIA1HULL SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALH07F9.
           05  SALH-REC-TYPE        PIC X(2).
           05  SALH-SALVAGE-NO            PIC X(12).
           05  SALH-HULL-REF              PIC X(10).
           05  SALH-PORT-OF-LOADING       PIC X(5).
           05  SALH-CANCELLED-FLAG        PIC X.
           05  SALH-REMARKS               PIC X(120).
           05  SALH-LIEN-FLAG             PIC X.
           05  SALH-VESSEL-NAME           PIC X(40).
           05  SALH-SURVEYOR-REF          PIC X(12).
           05  SALH-CURRENCY-CODE         PIC X(3).
           05  SALH-LINE-COUNT            PIC S9(9) COMP.
           05  SALH-STATUS-CODE           PIC X(3).
           05  SALH-APPROVED-FLAG         PIC X.
           05  SALH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALH-FILLER          PIC X(37).
