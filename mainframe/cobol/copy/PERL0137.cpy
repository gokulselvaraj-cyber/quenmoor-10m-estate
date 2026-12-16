      * ==================================================================
      * COPYBOOK : PERL0137 - EMEA LIABILITY PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERL0137.
           05  PERL-REC-TYPE        PIC X(2).
           05  PERL-PERIL-NO              PIC X(12).
           05  PERL-LIABILITY-REF         PIC X(16).
           05  PERL-COUNTRY-CODE          PIC X(2).
           05  PERL-LINE-COUNT            PIC S9(9) COMP.
           05  PERL-CARGO-CLASS           PIC X(4).
           05  PERL-PRIORITY              PIC S9(9) COMP.
           05  PERL-CONTACT-EMAIL         PIC X(80).
           05  PERL-VESSEL-NAME           PIC X(40).
           05  PERL-APPROVED-FLAG         PIC X.
           05  PERL-PORT-OF-LOADING       PIC X(5).
           05  PERL-LIEN-FLAG             PIC X.
           05  PERL-QUANTITY              PIC S9(9) COMP.
           05  PERL-FILLER          PIC X(35).
