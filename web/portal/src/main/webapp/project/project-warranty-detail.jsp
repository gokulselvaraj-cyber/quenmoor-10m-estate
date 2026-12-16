<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-warranty-detail: project warranty when the surveyor report arrives --%>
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
  <c:if test="${projectWarranty.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-warranty.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectWarranty.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-warranty.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectWarranty.voyageRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectWarranty.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectWarranty.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-warranty.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectWarranty.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-warranty.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${projectWarranty.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-warranty.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(projectWarranty.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${projectWarranty.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-warranty.priority.notice" />
    </div>
  </c:if>
  <c:if test="${projectWarranty.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-warranty.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(projectWarranty.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${projectWarranty.quantity == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectWarranty.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="warrantyNo">Warranty no</label>
    <input type="text" id="warrantyNo" name="warrantyNo" value="${fn:escapeXml(projectWarranty.warrantyNo)}" />
    <span class="hint"><fmt:message key="hint.warranty-no" /></span>
  </div>
  <c:choose>
    <c:when test="${projectWarranty.priority == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectWarranty.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectWarranty.projectRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-warranty.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectWarranty.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-warranty.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectWarranty.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-warranty.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(projectWarranty.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${projectWarranty.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-warranty.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectWarranty.sumInsured == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectWarranty.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(projectWarranty.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${projectWarranty.sumInsured == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectWarranty.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectWarranty.warrantyNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-warranty.warranty-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectWarranty.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-warranty.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${projectWarranty.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-warranty.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectWarranty.voyageRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectWarranty.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectWarranty.countryCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectWarranty.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectWarranty.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-warranty.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(projectWarranty.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectWarranty.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
