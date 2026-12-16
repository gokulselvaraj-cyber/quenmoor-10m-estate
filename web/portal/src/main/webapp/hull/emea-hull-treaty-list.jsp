<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-hull-treaty-list: emea hull treaty so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Hull Treaty" />
</jsp:include>
<div class="qnm-page qnm-emea-hull-treaty">
  <h1>Emea Hull Treaty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Treaty no</th>
      <th>Hull ref</th>
      <th>Deductible amount</th>
      <th>Line count</th>
      <th>Contact email</th>
      <th>Priority</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaHullTreatyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.treatyNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaHullTreaty.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-treaty.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullTreaty.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-treaty.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(emeaHullTreaty.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${emeaHullTreaty.treatyNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-treaty.treaty-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(emeaHullTreaty.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${emeaHullTreaty.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-treaty.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullTreaty.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-treaty.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullTreaty.treatyNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-treaty.treaty-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaHullTreaty.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${emeaHullTreaty.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-treaty.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaHullTreaty.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(emeaHullTreaty.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:if test="${emeaHullTreaty.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-treaty.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullTreaty.netAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullTreaty.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullTreaty.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-treaty.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaHullTreaty.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${emeaHullTreaty.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-treaty.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullTreaty.treatyNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-treaty.treaty-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullTreaty.hullRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullTreaty.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullTreaty.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-treaty.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullTreaty.priority == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullTreaty.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaHullTreaty.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${emeaHullTreaty.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-treaty.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullTreaty.treatyNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-treaty.treaty-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullTreaty.lienFlag == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullTreaty.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullTreaty.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-treaty.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullTreaty.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-treaty.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullTreaty.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-treaty.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaHullTreaty.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${emeaHullTreaty.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-treaty.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullTreaty.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullTreaty.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
