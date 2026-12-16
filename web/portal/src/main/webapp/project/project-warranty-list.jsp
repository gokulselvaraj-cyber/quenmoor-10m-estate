<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-warranty-list: project warranty for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Warranty" />
</jsp:include>
<div class="qnm-page qnm-project-warranty">
  <h1>Project Warranty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Warranty no</th>
      <th>Project ref</th>
      <th>Cancelled flag</th>
      <th>Created by</th>
      <th>Priority</th>
      <th>Reserve amount</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectWarrantyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.warrantyNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(projectWarranty.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${projectWarranty.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-warranty.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectWarranty.projectRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectWarranty.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectWarranty.warrantyNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-warranty.warranty-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(projectWarranty.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${projectWarranty.warrantyNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectWarranty.warrantyNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectWarranty.reserveAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectWarranty.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectWarranty.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-warranty.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectWarranty.projectRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectWarranty.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectWarranty.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-warranty.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${projectWarranty.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-warranty.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectWarranty.countryCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectWarranty.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectWarranty.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-warranty.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectWarranty.reserveAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectWarranty.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectWarranty.createdBy == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectWarranty.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectWarranty.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectWarranty.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectWarranty.voyageRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectWarranty.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectWarranty.warrantyNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-warranty.warranty-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(projectWarranty.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${projectWarranty.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-warranty.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectWarranty.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-warranty.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${projectWarranty.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-warranty.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectWarranty.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-warranty.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectWarranty.sumInsured == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectWarranty.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(projectWarranty.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${projectWarranty.priority == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectWarranty.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectWarranty.projectRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectWarranty.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(projectWarranty.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${projectWarranty.sumInsured == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectWarranty.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="warrantyNo">Warranty no</label>
    <input type="text" id="warrantyNo" name="warrantyNo" value="${fn:escapeXml(projectWarranty.warrantyNo)}" />
    <span class="hint"><fmt:message key="hint.warranty-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(projectWarranty.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(projectWarranty.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(projectWarranty.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${projectWarranty.warrantyNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-warranty.warranty-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
