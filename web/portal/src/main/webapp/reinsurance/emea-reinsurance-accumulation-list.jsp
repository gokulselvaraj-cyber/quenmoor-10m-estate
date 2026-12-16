<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-reinsurance-accumulation-list: emea reinsurance accumulation for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Reinsurance Accumulation" />
</jsp:include>
<div class="qnm-page qnm-emea-reinsurance-accumulation">
  <h1>Emea Reinsurance Accumulation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Accumulation no</th>
      <th>Reinsurance ref</th>
      <th>Effective date</th>
      <th>Created ts</th>
      <th>Insured name</th>
      <th>Reserve amount</th>
      <th>Expiry date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaReinsuranceAccumulationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.accumulationNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaReinsuranceAccumulation.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-accumulation.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(emeaReinsuranceAccumulation.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaReinsuranceAccumulation.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${emeaReinsuranceAccumulation.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-accumulation.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceAccumulation.reserveAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceAccumulation.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaReinsuranceAccumulation.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaReinsuranceAccumulation.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${emeaReinsuranceAccumulation.accumulationNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-accumulation.accumulation-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceAccumulation.effectiveDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceAccumulation.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaReinsuranceAccumulation.settlementDate == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceAccumulation.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(emeaReinsuranceAccumulation.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${emeaReinsuranceAccumulation.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-accumulation.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceAccumulation.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-accumulation.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceAccumulation.portOfDischarge == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceAccumulation.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceAccumulation.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-accumulation.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceAccumulation.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-accumulation.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceAccumulation.portOfDischarge == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceAccumulation.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceAccumulation.reinsuranceRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-accumulation.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceAccumulation.createdTs == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceAccumulation.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceAccumulation.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-accumulation.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceAccumulation.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-accumulation.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaReinsuranceAccumulation.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaReinsuranceAccumulation.createdTs == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceAccumulation.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaReinsuranceAccumulation.portOfDischarge == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceAccumulation.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
