      * ==================================================================
      * COPYBOOK : PERM03OJ - GULF MARINE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERM03OJ.
           05  PERM-REC-TYPE        PIC X(2).
           05  PERM-PERIL-NO              PIC X(12).
           05  PERM-MARINE-REF            PIC X(16).
           05  PERM-CURRENCY-CODE         PIC X(3).
           05  PERM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERM-APPROVED-FLAG         PIC X.
           05  PERM-LIEN-FLAG             PIC X.
           05  PERM-STATUS-CODE           PIC X(3).
           05  PERM-EXPIRY-DATE           PIC 9(8).
           05  PERM-EXPIRY-DATE-R REDEFINES PERM-EXPIRY-DATE.
               10  PERM-YYYY  PIC 9(4).
               10  PERM-MM    PIC 99.
               10  PERM-DD    PIC 99.
           05  PERM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERM-VESSEL-NAME           PIC X(40).
           05  PERM-FILLER          PIC X(35).
