<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-settlement-summary: hull settlement before it reaches the ledger --%>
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
  <c:if test="${hullSettlement.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-settlement.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullSettlement.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-settlement.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullSettlement.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-settlement.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSettlement.ratePct == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSettlement.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullSettlement.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(hullSettlement.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${hullSettlement.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-settlement.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${hullSettlement.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-settlement.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSettlement.quantity == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSettlement.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(hullSettlement.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${hullSettlement.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-settlement.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(hullSettlement.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${hullSettlement.lienFlag == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSettlement.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullSettlement.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-settlement.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullSettlement.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${hullSettlement.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-settlement.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullSettlement.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-settlement.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullSettlement.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-settlement.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullSettlement.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-settlement.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(hullSettlement.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(hullSettlement.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(hullSettlement.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${hullSettlement.deductibleAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSettlement.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullSettlement.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-settlement.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${hullSettlement.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-settlement.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSettlement.createdBy == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSettlement.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullSettlement.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-settlement.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullSettlement.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-settlement.updated-ts.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
