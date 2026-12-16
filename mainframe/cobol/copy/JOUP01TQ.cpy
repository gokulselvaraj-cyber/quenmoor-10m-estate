      * ==================================================================
      * COPYBOOK : JOUP01TQ - AMER PROJECT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUP01TQ.
           05  JOUP-REC-TYPE        PIC X(2).
           05  JOUP-JOURNAL-NO            PIC X(12).
           05  JOUP-PROJECT-REF           PIC X(16).
           05  JOUP-STATUS-CODE           PIC X(3).
           05  JOUP-SURVEYOR-REF          PIC X(12).
           05  JOUP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUP-CONTACT-EMAIL         PIC X(80).
           05  JOUP-LIEN-FLAG             PIC X.
           05  JOUP-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUP-BROKER-REF            PIC X(14).
           05  JOUP-QUANTITY              PIC S9(9) COMP.
           05  JOUP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUP-FILLER          PIC X(30).
