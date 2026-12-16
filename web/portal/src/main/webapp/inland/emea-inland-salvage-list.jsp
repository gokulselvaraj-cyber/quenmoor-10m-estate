<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-inland-salvage-list: emea inland salvage once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Inland Salvage" />
</jsp:include>
<div class="qnm-page qnm-emea-inland-salvage">
  <h1>Emea Inland Salvage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Salvage no</th>
      <th>Inland ref</th>
      <th>Port of discharge</th>
      <th>Created ts</th>
      <th>Rate pct</th>
      <th>Effective date</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaInlandSalvageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.salvageNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaInlandSalvage.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-salvage.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandSalvage.effectiveDate == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandSalvage.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandSalvage.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-salvage.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandSalvage.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-salvage.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(emeaInlandSalvage.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaInlandSalvage.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${emeaInlandSalvage.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-salvage.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="salvageNo">Salvage no</label>
    <input type="text" id="salvageNo" name="salvageNo" value="${fn:escapeXml(emeaInlandSalvage.salvageNo)}" />
    <span class="hint"><fmt:message key="hint.salvage-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(emeaInlandSalvage.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandSalvage.salvageNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandSalvage.salvageNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaInlandSalvage.createdBy == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandSalvage.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandSalvage.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-salvage.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandSalvage.vesselName == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandSalvage.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandSalvage.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-salvage.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandSalvage.ratePct == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandSalvage.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaInlandSalvage.brokerRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandSalvage.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaInlandSalvage.deductibleAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandSalvage.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaInlandSalvage.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${emeaInlandSalvage.salvageNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-salvage.salvage-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandSalvage.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandSalvage.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
