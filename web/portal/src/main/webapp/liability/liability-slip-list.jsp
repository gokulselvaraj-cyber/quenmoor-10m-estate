<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-slip-list: liability slip for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Slip" />
</jsp:include>
<div class="qnm-page qnm-liability-slip">
  <h1>Liability Slip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Slip no</th>
      <th>Liability ref</th>
      <th>Reserve amount</th>
      <th>Expiry date</th>
      <th>Rate pct</th>
      <th>Approved flag</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilitySlipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.slipNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(liabilitySlip.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(liabilitySlip.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(liabilitySlip.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilitySlip.slipNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.slipNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilitySlip.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-slip.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilitySlip.ratePct == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilitySlip.lineCount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilitySlip.liabilityRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(liabilitySlip.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilitySlip.ratePct == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilitySlip.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-slip.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(liabilitySlip.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${liabilitySlip.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-slip.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilitySlip.createdBy == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(liabilitySlip.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilitySlip.reserveAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilitySlip.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-slip.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilitySlip.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilitySlip.effectiveDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(liabilitySlip.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${liabilitySlip.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-slip.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${liabilitySlip.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-slip.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilitySlip.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-slip.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilitySlip.liabilityRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(liabilitySlip.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${liabilitySlip.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-slip.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilitySlip.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-slip.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${liabilitySlip.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-slip.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilitySlip.updatedTs == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilitySlip.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-slip.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(liabilitySlip.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${liabilitySlip.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-slip.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilitySlip.ratePct == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilitySlip.slipNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-slip.slip-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(liabilitySlip.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${liabilitySlip.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-slip.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilitySlip.ratePct == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilitySlip.ratePct}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
