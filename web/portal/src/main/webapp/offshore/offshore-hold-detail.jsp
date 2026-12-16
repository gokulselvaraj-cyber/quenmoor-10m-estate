<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-hold-detail: offshore hold when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Hold" />
</jsp:include>
<div class="qnm-page qnm-offshore-hold">
  <h1>Offshore Hold</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Hold no</th>
      <th>Offshore ref</th>
      <th>Gross amount</th>
      <th>Country code</th>
      <th>Line count</th>
      <th>Vessel name</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreHoldList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.holdNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreHold.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:if test="${offshoreHold.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-hold.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreHold.offshoreRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreHold.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreHold.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-hold.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreHold.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-hold.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreHold.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-hold.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreHold.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-hold.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreHold.holdNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreHold.holdNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreHold.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-hold.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(offshoreHold.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreHold.vesselName == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreHold.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(offshoreHold.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(offshoreHold.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreHold.portOfLoading == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreHold.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreHold.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-hold.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreHold.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-hold.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(offshoreHold.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreHold.holdNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreHold.holdNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreHold.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-hold.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreHold.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-hold.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreHold.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-hold.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(offshoreHold.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreHold.settlementDate == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreHold.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreHold.holdNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreHold.holdNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreHold.taxAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreHold.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreHold.holdNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-hold.hold-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreHold.offshoreRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-hold.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreHold.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-hold.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreHold.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-hold.vessel-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
