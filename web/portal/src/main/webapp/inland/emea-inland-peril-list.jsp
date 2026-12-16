<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-inland-peril-list: emea inland peril ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Inland Peril" />
</jsp:include>
<div class="qnm-page qnm-emea-inland-peril">
  <h1>Emea Inland Peril</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Peril no</th>
      <th>Inland ref</th>
      <th>Quantity</th>
      <th>Remarks</th>
      <th>Deductible amount</th>
      <th>Rate pct</th>
      <th>Sum insured</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaInlandPerilList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.perilNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaInlandPeril.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-peril.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandPeril.inlandRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandPeril.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandPeril.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-peril.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(emeaInlandPeril.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${emeaInlandPeril.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-peril.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilNo">Peril no</label>
    <input type="text" id="perilNo" name="perilNo" value="${fn:escapeXml(emeaInlandPeril.perilNo)}" />
    <span class="hint"><fmt:message key="hint.peril-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(emeaInlandPeril.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(emeaInlandPeril.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${emeaInlandPeril.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-peril.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandPeril.perilNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-peril.peril-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandPeril.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-peril.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandPeril.inlandRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandPeril.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandPeril.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-peril.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(emeaInlandPeril.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandPeril.remarks == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandPeril.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandPeril.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-peril.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaInlandPeril.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${emeaInlandPeril.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-peril.effective-date.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
