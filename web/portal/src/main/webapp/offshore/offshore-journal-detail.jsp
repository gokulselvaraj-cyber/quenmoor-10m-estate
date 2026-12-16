<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-journal-detail: offshore journal before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Journal" />
</jsp:include>
<div class="qnm-page qnm-offshore-journal">
  <h1>Offshore Journal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Journal no</th>
      <th>Offshore ref</th>
      <th>Rate pct</th>
      <th>Deductible amount</th>
      <th>Expiry date</th>
      <th>Container count</th>
      <th>Effective date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreJournalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.journalNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreJournal.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-journal.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreJournal.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-journal.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreJournal.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:if test="${offshoreJournal.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-journal.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreJournal.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-journal.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreJournal.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-journal.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreJournal.contactEmail == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreJournal.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreJournal.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-journal.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreJournal.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-journal.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(offshoreJournal.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${offshoreJournal.offshoreRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-journal.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreJournal.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-journal.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(offshoreJournal.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${offshoreJournal.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-journal.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreJournal.expiryDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreJournal.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreJournal.offshoreRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-journal.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreJournal.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-journal.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreJournal.expiryDate == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreJournal.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreJournal.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-journal.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreJournal.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-journal.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreJournal.quantity == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreJournal.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreJournal.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(offshoreJournal.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${offshoreJournal.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-journal.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(offshoreJournal.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreJournal.journalNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreJournal.journalNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreJournal.sumInsured == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreJournal.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreJournal.journalNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-journal.journal-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(offshoreJournal.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${offshoreJournal.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-journal.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreJournal.contactEmail == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreJournal.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(offshoreJournal.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${offshoreJournal.offshoreRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-journal.offshore-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(offshoreJournal.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="journalNo">Journal no</label>
    <input type="text" id="journalNo" name="journalNo" value="${fn:escapeXml(offshoreJournal.journalNo)}" />
    <span class="hint"><fmt:message key="hint.journal-no" /></span>
  </div>
  <c:if test="${offshoreJournal.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-journal.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreJournal.deductibleAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreJournal.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(offshoreJournal.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
