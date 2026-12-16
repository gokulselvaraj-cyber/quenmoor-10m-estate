      * ==================================================================
      * COPYBOOK : LIMP042E - BALTIC PROJECT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMP042E.
           05  LIMP-REC-TYPE        PIC X(2).
           05  LIMP-LIMIT-NO              PIC X(12).
           05  LIMP-PROJECT-REF           PIC X(10).
           05  LIMP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMP-PORT-OF-LOADING       PIC X(5).
           05  LIMP-LINE-COUNT            PIC S9(9) COMP.
           05  LIMP-CARGO-CLASS           PIC X(4).
           05  LIMP-REMARKS               PIC X(120).
           05  LIMP-APPROVED-FLAG         PIC X.
           05  LIMP-PERIL-CODE            PIC X(4).
           05  LIMP-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMP-STATUS-CODE           PIC X(3).
           05  LIMP-CONTACT-EMAIL         PIC X(80).
           05  LIMP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMP-BROKER-REF            PIC X(14).
           05  LIMP-FILLER          PIC X(30).
