<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-settlement-edit: hull settlement for the nightly close --%>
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
  <c:if test="${hullSettlement.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-settlement.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(hullSettlement.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${hullSettlement.quantity gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-settlement.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${hullSettlement.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-settlement.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(hullSettlement.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${hullSettlement.cargoClass == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSettlement.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullSettlement.treatyRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSettlement.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullSettlement.settlementNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-settlement.settlement-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullSettlement.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-settlement.vessel-name.notice" />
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
  <c:if test="${hullSettlement.settlementNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-settlement.settlement-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullSettlement.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-settlement.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementNo">Settlement no</label>
    <input type="text" id="settlementNo" name="settlementNo" value="${fn:escapeXml(hullSettlement.settlementNo)}" />
    <span class="hint"><fmt:message key="hint.settlement-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(hullSettlement.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${hullSettlement.createdBy == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSettlement.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullSettlement.lienFlag == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSettlement.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullSettlement.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-settlement.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(hullSettlement.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${hullSettlement.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-settlement.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullSettlement.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(hullSettlement.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullSettlement.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
