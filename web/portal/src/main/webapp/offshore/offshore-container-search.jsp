<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-container-search: offshore container when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Container" />
</jsp:include>
<div class="qnm-page qnm-offshore-container">
  <h1>Offshore Container</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Container no</th>
      <th>Offshore ref</th>
      <th>Reserve amount</th>
      <th>Status code</th>
      <th>Remarks</th>
      <th>Lien flag</th>
      <th>Settlement date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreContainerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.containerNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(offshoreContainer.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreContainer.settlementDate == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreContainer.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreContainer.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-container.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreContainer.containerNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-container.container-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreContainer.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-container.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreContainer.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-container.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreContainer.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-container.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(offshoreContainer.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreContainer.containerNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreContainer.containerNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreContainer.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-container.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreContainer.offshoreRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreContainer.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreContainer.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-container.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreContainer.settlementDate == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreContainer.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreContainer.countryCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreContainer.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreContainer.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-container.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreContainer.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreContainer.countryCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreContainer.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(offshoreContainer.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${offshoreContainer.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-container.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreContainer.containerNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreContainer.containerNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreContainer.countryCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreContainer.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreContainer.statusCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreContainer.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreContainer.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-container.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreContainer.settlementDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreContainer.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(offshoreContainer.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(offshoreContainer.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
