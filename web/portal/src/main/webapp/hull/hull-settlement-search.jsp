<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-settlement-search: hull settlement once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Settlement" />
</jsp:include>
<div class="qnm-page qnm-hull-settlement">
  <h1>Hull Settlement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Settlement no</th>
      <th>Hull ref</th>
      <th>Vessel name</th>
      <th>Rate pct</th>
      <th>Effective date</th>
      <th>Created ts</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullSettlementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.settlementNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullSettlement.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-settlement.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullSettlement.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-settlement.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${hullSettlement.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-settlement.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${hullSettlement.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-settlement.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${hullSettlement.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-settlement.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${hullSettlement.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-settlement.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSettlement.createdTs == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSettlement.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(hullSettlement.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${hullSettlement.hullRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSettlement.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullSettlement.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-settlement.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(hullSettlement.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${hullSettlement.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-settlement.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullSettlement.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${hullSettlement.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-settlement.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSettlement.cargoClass == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSettlement.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(hullSettlement.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${hullSettlement.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-settlement.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${hullSettlement.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-settlement.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(hullSettlement.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(hullSettlement.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(hullSettlement.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(hullSettlement.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${hullSettlement.settlementNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSettlement.settlementNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
