<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-hold-list: broker hold when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Hold" />
</jsp:include>
<div class="qnm-page qnm-broker-hold">
  <h1>Broker Hold</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Hold no</th>
      <th>Broker ref</th>
      <th>Tax amount</th>
      <th>Voyage ref</th>
      <th>Gross amount</th>
      <th>Country code</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerHoldList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.holdNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerHold.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-hold.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(brokerHold.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerHold.countryCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerHold.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerHold.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-hold.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerHold.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-hold.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerHold.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-hold.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${brokerHold.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-hold.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerHold.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-hold.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerHold.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-hold.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${brokerHold.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-hold.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerHold.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-hold.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(brokerHold.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerHold.expiryDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerHold.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerHold.statusCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerHold.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerHold.holdNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-hold.hold-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(brokerHold.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerHold.updatedTs == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerHold.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(brokerHold.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerHold.updatedTs == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerHold.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(brokerHold.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${brokerHold.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-hold.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerHold.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-hold.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(brokerHold.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(brokerHold.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerHold.statusCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerHold.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerHold.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-hold.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(brokerHold.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${brokerHold.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-hold.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerHold.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-hold.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerHold.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-hold.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerHold.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-hold.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(brokerHold.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerHold.cargoClass == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerHold.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerHold.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${brokerHold.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-hold.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerHold.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-hold.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(brokerHold.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(brokerHold.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
