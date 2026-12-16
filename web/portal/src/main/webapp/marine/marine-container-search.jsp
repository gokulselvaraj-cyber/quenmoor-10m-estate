<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-container-search: marine container for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Container" />
</jsp:include>
<div class="qnm-page qnm-marine-container">
  <h1>Marine Container</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Container no</th>
      <th>Marine ref</th>
      <th>Voyage ref</th>
      <th>Approved flag</th>
      <th>Peril code</th>
      <th>Reserve amount</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineContainerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.containerNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineContainer.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-container.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineContainer.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-container.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineContainer.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-container.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${marineContainer.quantity gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-container.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marineContainer.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${marineContainer.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-container.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${marineContainer.containerNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-container.container-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineContainer.reserveAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineContainer.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineContainer.containerNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineContainer.containerNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineContainer.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-container.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${marineContainer.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-container.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineContainer.reserveAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineContainer.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineContainer.containerNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineContainer.containerNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marineContainer.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(marineContainer.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${marineContainer.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-container.marine-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marineContainer.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${marineContainer.containerNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-container.container-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(marineContainer.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(marineContainer.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${marineContainer.grossAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineContainer.grossAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
