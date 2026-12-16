<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-vessel-search: reinsurance vessel when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Vessel" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-vessel">
  <h1>Reinsurance Vessel</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Vessel no</th>
      <th>Reinsurance ref</th>
      <th>Updated ts</th>
      <th>Gross amount</th>
      <th>Country code</th>
      <th>Broker ref</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceVesselList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.vesselNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${reinsuranceVessel.treatyRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceVessel.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceVessel.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-vessel.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceVessel.sumInsured == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceVessel.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceVessel.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-vessel.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceVessel.createdTs == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceVessel.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceVessel.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-vessel.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(reinsuranceVessel.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${reinsuranceVessel.reinsuranceRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-vessel.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceVessel.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-vessel.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(reinsuranceVessel.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceVessel.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(reinsuranceVessel.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${reinsuranceVessel.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-vessel.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceVessel.updatedTs == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceVessel.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceVessel.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-vessel.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(reinsuranceVessel.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${reinsuranceVessel.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-vessel.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceVessel.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-vessel.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceVessel.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-vessel.created-by.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
