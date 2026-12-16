<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-marine-vessel-list: emea marine vessel for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Marine Vessel" />
</jsp:include>
<div class="qnm-page qnm-emea-marine-vessel">
  <h1>Emea Marine Vessel</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Vessel no</th>
      <th>Marine ref</th>
      <th>Container count</th>
      <th>Sum insured</th>
      <th>Reserve amount</th>
      <th>Cargo class</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaMarineVesselList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.vesselNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaMarineVessel.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${emeaMarineVessel.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-vessel.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineVessel.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-vessel.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(emeaMarineVessel.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${emeaMarineVessel.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-vessel.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(emeaMarineVessel.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaMarineVessel.sumInsured == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineVessel.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineVessel.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-vessel.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(emeaMarineVessel.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(emeaMarineVessel.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${emeaMarineVessel.vesselNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-vessel.vessel-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineVessel.approvedFlag == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineVessel.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineVessel.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-vessel.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaMarineVessel.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${emeaMarineVessel.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-vessel.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineVessel.vesselNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineVessel.vesselNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineVessel.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-vessel.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineVessel.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-vessel.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineVessel.deductibleAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineVessel.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineVessel.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-vessel.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineVessel.vesselNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineVessel.vesselNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineVessel.vesselNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-vessel.vessel-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineVessel.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-vessel.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineVessel.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-vessel.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(emeaMarineVessel.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaMarineVessel.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${emeaMarineVessel.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-vessel.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(emeaMarineVessel.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaMarineVessel.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaMarineVessel.lienFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineVessel.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(emeaMarineVessel.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaMarineVessel.sumInsured == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineVessel.sumInsured}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
