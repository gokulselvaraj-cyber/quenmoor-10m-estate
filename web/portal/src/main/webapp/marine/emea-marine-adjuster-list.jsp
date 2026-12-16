<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-marine-adjuster-list: emea marine adjuster for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Marine Adjuster" />
</jsp:include>
<div class="qnm-page qnm-emea-marine-adjuster">
  <h1>Emea Marine Adjuster</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Adjuster no</th>
      <th>Marine ref</th>
      <th>Tax amount</th>
      <th>Line count</th>
      <th>Sum insured</th>
      <th>Rate pct</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaMarineAdjusterList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.adjusterNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaMarineAdjuster.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-adjuster.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineAdjuster.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-adjuster.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaMarineAdjuster.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${emeaMarineAdjuster.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-adjuster.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaMarineAdjuster.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaMarineAdjuster.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${emeaMarineAdjuster.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-adjuster.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineAdjuster.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-adjuster.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaMarineAdjuster.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(emeaMarineAdjuster.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${emeaMarineAdjuster.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-adjuster.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineAdjuster.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-adjuster.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(emeaMarineAdjuster.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaMarineAdjuster.ratePct == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineAdjuster.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(emeaMarineAdjuster.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(emeaMarineAdjuster.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaMarineAdjuster.marineRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineAdjuster.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineAdjuster.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-adjuster.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineAdjuster.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-adjuster.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineAdjuster.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-adjuster.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineAdjuster.settlementDate == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineAdjuster.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaMarineAdjuster.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${emeaMarineAdjuster.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-adjuster.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineAdjuster.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-adjuster.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(emeaMarineAdjuster.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(emeaMarineAdjuster.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
