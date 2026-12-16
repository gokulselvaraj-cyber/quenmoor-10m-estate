<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-vessel-detail: marine vessel ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Vessel" />
</jsp:include>
<div class="qnm-page qnm-marine-vessel">
  <h1>Marine Vessel</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Vessel no</th>
      <th>Marine ref</th>
      <th>Remarks</th>
      <th>Voyage ref</th>
      <th>Container count</th>
      <th>Gross weight kg</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineVesselList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.vesselNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineVessel.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-vessel.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineVessel.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-vessel.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(marineVessel.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${marineVessel.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-vessel.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineVessel.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-vessel.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselNo">Vessel no</label>
    <input type="text" id="vesselNo" name="vesselNo" value="${fn:escapeXml(marineVessel.vesselNo)}" />
    <span class="hint"><fmt:message key="hint.vessel-no" /></span>
  </div>
  <c:if test="${marineVessel.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-vessel.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineVessel.currencyCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVessel.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineVessel.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-vessel.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(marineVessel.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(marineVessel.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marineVessel.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineVessel.sumInsured == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVessel.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(marineVessel.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(marineVessel.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineVessel.remarks == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVessel.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineVessel.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-vessel.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${marineVessel.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-vessel.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineVessel.vesselNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-vessel.vessel-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineVessel.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-vessel.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineVessel.sumInsured == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVessel.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineVessel.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-vessel.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineVessel.reserveAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineVessel.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
