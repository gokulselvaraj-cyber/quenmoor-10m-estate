      * ==================================================================
      * COPYBOOK : LIMT031Q - IBERIA TRANSIT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMT031Q.
           05  LIMT-REC-TYPE        PIC X(2).
           05  LIMT-LIMIT-NO              PIC X(12).
           05  LIMT-TRANSIT-REF           PIC X(12).
           05  LIMT-INSURED-NAME          PIC X(60).
           05  LIMT-VOYAGE-REF            PIC X(16).
           05  LIMT-CREATED-BY            PIC X(12).
           05  LIMT-LINE-COUNT            PIC S9(9) COMP.
           05  LIMT-REMARKS               PIC X(120).
           05  LIMT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMT-CONTACT-EMAIL         PIC X(80).
           05  LIMT-VESSEL-NAME           PIC X(40).
           05  LIMT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMT-FILLER          PIC X(30).
