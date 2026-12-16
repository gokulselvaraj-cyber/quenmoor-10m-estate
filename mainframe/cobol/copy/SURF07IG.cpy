      * ==================================================================
      * COPYBOOK : SURF07IG - IBERIA1FLEET SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURF07IG.
           05  SURF-REC-TYPE        PIC X(2).
           05  SURF-SURVEYOR-NO           PIC X(12).
           05  SURF-FLEET-REF             PIC X(16).
           05  SURF-BROKER-REF            PIC X(14).
           05  SURF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURF-APPROVED-FLAG         PIC X.
           05  SURF-PERIL-CODE            PIC X(4).
           05  SURF-LINE-COUNT            PIC S9(9) COMP.
           05  SURF-VOYAGE-REF            PIC X(16).
           05  SURF-INSURED-NAME          PIC X(60).
           05  SURF-STATUS-CODE           PIC X(3).
           05  SURF-LIEN-FLAG             PIC X.
           05  SURF-PRIORITY              PIC S9(9) COMP.
           05  SURF-FILLER          PIC X(32).
