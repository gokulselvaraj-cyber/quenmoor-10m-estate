<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-instalment-list: fleet instalment once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Instalment" />
</jsp:include>
<div class="qnm-page qnm-fleet-instalment">
  <h1>Fleet Instalment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Instalment no</th>
      <th>Fleet ref</th>
      <th>Cancelled flag</th>
      <th>Reserve amount</th>
      <th>Updated ts</th>
      <th>Vessel name</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetInstalmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.instalmentNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(fleetInstalment.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(fleetInstalment.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${fleetInstalment.instalmentNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-instalment.instalment-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInstalment.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-instalment.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetInstalment.sumInsured == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInstalment.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetInstalment.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-instalment.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(fleetInstalment.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${fleetInstalment.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-instalment.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(fleetInstalment.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${fleetInstalment.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-instalment.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetInstalment.fleetRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInstalment.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetInstalment.sumInsured == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInstalment.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(fleetInstalment.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${fleetInstalment.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-instalment.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInstalment.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-instalment.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="instalmentNo">Instalment no</label>
    <input type="text" id="instalmentNo" name="instalmentNo" value="${fn:escapeXml(fleetInstalment.instalmentNo)}" />
    <span class="hint"><fmt:message key="hint.instalment-no" /></span>
  </div>
  <c:if test="${fleetInstalment.fleetRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-instalment.fleet-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInstalment.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-instalment.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetInstalment.cancelledFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInstalment.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetInstalment.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-instalment.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInstalment.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-instalment.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInstalment.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-instalment.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetInstalment.vesselName == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInstalment.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetInstalment.fleetRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInstalment.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(fleetInstalment.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${fleetInstalment.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-instalment.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInstalment.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-instalment.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(fleetInstalment.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(fleetInstalment.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${fleetInstalment.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-instalment.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(fleetInstalment.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetInstalment.voyageRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInstalment.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetInstalment.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-instalment.sum-insured.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
