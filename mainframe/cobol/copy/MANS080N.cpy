      * ==================================================================
      * COPYBOOK : MANS080N - GULF1STORAGE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANS080N.
           05  MANS-REC-TYPE        PIC X(2).
           05  MANS-MANIFEST-NO           PIC X(12).
           05  MANS-STORAGE-REF           PIC X(12).
           05  MANS-TREATY-REF            PIC X(12).
           05  MANS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANS-CANCELLED-FLAG        PIC X.
           05  MANS-COUNTRY-CODE          PIC X(2).
           05  MANS-PORT-OF-LOADING       PIC X(5).
           05  MANS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANS-CONTACT-EMAIL         PIC X(80).
           05  MANS-FILLER          PIC X(39).
