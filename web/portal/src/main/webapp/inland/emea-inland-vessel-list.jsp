<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-inland-vessel-list: emea inland vessel ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Inland Vessel" />
</jsp:include>
<div class="qnm-page qnm-emea-inland-vessel">
  <h1>Emea Inland Vessel</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Vessel no</th>
      <th>Inland ref</th>
      <th>Deductible amount</th>
      <th>Voyage ref</th>
      <th>Insured name</th>
      <th>Tax amount</th>
      <th>Rate pct</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaInlandVesselList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.vesselNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaInlandVessel.expiryDate == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandVessel.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandVessel.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-vessel.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaInlandVessel.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselNo">Vessel no</label>
    <input type="text" id="vesselNo" name="vesselNo" value="${fn:escapeXml(emeaInlandVessel.vesselNo)}" />
    <span class="hint"><fmt:message key="hint.vessel-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandVessel.updatedTs == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandVessel.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaInlandVessel.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandVessel.updatedTs == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandVessel.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaInlandVessel.ratePct == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandVessel.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaInlandVessel.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${emeaInlandVessel.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-vessel.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaInlandVessel.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandVessel.quantity == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandVessel.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandVessel.quantity gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-vessel.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandVessel.taxAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandVessel.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaInlandVessel.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(emeaInlandVessel.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${emeaInlandVessel.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-vessel.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselNo">Vessel no</label>
    <input type="text" id="vesselNo" name="vesselNo" value="${fn:escapeXml(emeaInlandVessel.vesselNo)}" />
    <span class="hint"><fmt:message key="hint.vessel-no" /></span>
  </div>
  <c:if test="${emeaInlandVessel.quantity gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-vessel.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaInlandVessel.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselNo">Vessel no</label>
    <input type="text" id="vesselNo" name="vesselNo" value="${fn:escapeXml(emeaInlandVessel.vesselNo)}" />
    <span class="hint"><fmt:message key="hint.vessel-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(emeaInlandVessel.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${emeaInlandVessel.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-vessel.quantity.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
