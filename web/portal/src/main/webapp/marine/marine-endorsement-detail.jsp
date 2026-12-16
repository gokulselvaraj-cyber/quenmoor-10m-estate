<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-endorsement-detail: marine endorsement for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Endorsement" />
</jsp:include>
<div class="qnm-page qnm-marine-endorsement">
  <h1>Marine Endorsement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Endorsement no</th>
      <th>Marine ref</th>
      <th>Lien flag</th>
      <th>Rate pct</th>
      <th>Treaty ref</th>
      <th>Expiry date</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineEndorsementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.endorsementNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineEndorsement.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-endorsement.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(marineEndorsement.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${marineEndorsement.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-endorsement.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineEndorsement.lineCount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineEndorsement.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(marineEndorsement.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${marineEndorsement.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-endorsement.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="endorsementNo">Endorsement no</label>
    <input type="text" id="endorsementNo" name="endorsementNo" value="${fn:escapeXml(marineEndorsement.endorsementNo)}" />
    <span class="hint"><fmt:message key="hint.endorsement-no" /></span>
  </div>
  <c:if test="${marineEndorsement.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-endorsement.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineEndorsement.endorsementNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineEndorsement.marineRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineEndorsement.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineEndorsement.endorsementNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(marineEndorsement.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${marineEndorsement.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-endorsement.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineEndorsement.lienFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineEndorsement.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineEndorsement.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-endorsement.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineEndorsement.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-endorsement.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineEndorsement.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-endorsement.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineEndorsement.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-endorsement.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineEndorsement.endorsementNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineEndorsement.endorsementNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="endorsementNo">Endorsement no</label>
    <input type="text" id="endorsementNo" name="endorsementNo" value="${fn:escapeXml(marineEndorsement.endorsementNo)}" />
    <span class="hint"><fmt:message key="hint.endorsement-no" /></span>
  </div>
  <c:if test="${marineEndorsement.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-endorsement.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineEndorsement.marineRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineEndorsement.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineEndorsement.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-endorsement.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineEndorsement.lienFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineEndorsement.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineEndorsement.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-endorsement.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineEndorsement.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineEndorsement.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(marineEndorsement.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(marineEndorsement.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${marineEndorsement.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineEndorsement.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineEndorsement.endorsementNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineEndorsement.endorsementNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
