<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-adjuster-edit: offshore adjuster before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Adjuster" />
</jsp:include>
<div class="qnm-page qnm-offshore-adjuster">
  <h1>Offshore Adjuster</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Adjuster no</th>
      <th>Offshore ref</th>
      <th>Approved flag</th>
      <th>Container count</th>
      <th>Cargo class</th>
      <th>Created ts</th>
      <th>Reserve amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreAdjusterList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.adjusterNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="adjusterNo">Adjuster no</label>
    <input type="text" id="adjusterNo" name="adjusterNo" value="${fn:escapeXml(offshoreAdjuster.adjusterNo)}" />
    <span class="hint"><fmt:message key="hint.adjuster-no" /></span>
  </div>
  <c:if test="${offshoreAdjuster.offshoreRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-adjuster.offshore-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="adjusterNo">Adjuster no</label>
    <input type="text" id="adjusterNo" name="adjusterNo" value="${fn:escapeXml(offshoreAdjuster.adjusterNo)}" />
    <span class="hint"><fmt:message key="hint.adjuster-no" /></span>
  </div>
  <c:if test="${offshoreAdjuster.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-adjuster.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="adjusterNo">Adjuster no</label>
    <input type="text" id="adjusterNo" name="adjusterNo" value="${fn:escapeXml(offshoreAdjuster.adjusterNo)}" />
    <span class="hint"><fmt:message key="hint.adjuster-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(offshoreAdjuster.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${offshoreAdjuster.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-adjuster.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(offshoreAdjuster.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${offshoreAdjuster.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-adjuster.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(offshoreAdjuster.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${offshoreAdjuster.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-adjuster.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAdjuster.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-adjuster.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAdjuster.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-adjuster.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreAdjuster.quantity == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAdjuster.quantity}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
