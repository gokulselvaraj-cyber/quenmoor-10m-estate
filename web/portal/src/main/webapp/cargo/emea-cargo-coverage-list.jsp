<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-cargo-coverage-list: emea cargo coverage before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Cargo Coverage" />
</jsp:include>
<div class="qnm-page qnm-emea-cargo-coverage">
  <h1>Emea Cargo Coverage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Coverage no</th>
      <th>Cargo ref</th>
      <th>Gross weight kg</th>
      <th>Insured name</th>
      <th>Rate pct</th>
      <th>Updated ts</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaCargoCoverageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.coverageNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaCargoCoverage.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-coverage.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoCoverage.brokerRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoCoverage.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaCargoCoverage.createdTs == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoCoverage.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoCoverage.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-coverage.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaCargoCoverage.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${emeaCargoCoverage.coverageNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-coverage.coverage-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoCoverage.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-coverage.cargo-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(emeaCargoCoverage.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${emeaCargoCoverage.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-coverage.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoCoverage.coverageNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-coverage.coverage-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoCoverage.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-coverage.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(emeaCargoCoverage.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${emeaCargoCoverage.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-coverage.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(emeaCargoCoverage.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaCargoCoverage.ratePct == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoCoverage.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaCargoCoverage.ratePct == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoCoverage.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(emeaCargoCoverage.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${emeaCargoCoverage.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-coverage.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoCoverage.coverageNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-coverage.coverage-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(emeaCargoCoverage.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaCargoCoverage.cargoRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoCoverage.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoCoverage.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-coverage.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(emeaCargoCoverage.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(emeaCargoCoverage.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaCargoCoverage.containerCount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoCoverage.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoCoverage.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-coverage.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaCargoCoverage.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaCargoCoverage.grossWeightKg == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoCoverage.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoCoverage.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-coverage.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaCargoCoverage.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(emeaCargoCoverage.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${emeaCargoCoverage.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-coverage.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(emeaCargoCoverage.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${emeaCargoCoverage.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-coverage.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoCoverage.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-coverage.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoCoverage.priority gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-coverage.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoCoverage.grossWeightKg == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoCoverage.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoCoverage.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-coverage.insured-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
