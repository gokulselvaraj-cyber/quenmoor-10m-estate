      * ==================================================================
      * COPYBOOK : JOUP041Q - BALTIC PROJECT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUP041Q.
           05  JOUP-REC-TYPE        PIC X(2).
           05  JOUP-JOURNAL-NO            PIC X(12).
           05  JOUP-PROJECT-REF           PIC X(16).
           05  JOUP-PRIORITY              PIC S9(9) COMP.
           05  JOUP-CONTACT-EMAIL         PIC X(80).
           05  JOUP-CARGO-CLASS           PIC X(4).
           05  JOUP-LINE-COUNT            PIC S9(9) COMP.
           05  JOUP-BROKER-REF            PIC X(14).
           05  JOUP-TREATY-REF            PIC X(12).
           05  JOUP-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUP-PERIL-CODE            PIC X(4).
           05  JOUP-FILLER          PIC X(30).
