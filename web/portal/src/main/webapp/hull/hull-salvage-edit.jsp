<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-salvage-edit: hull salvage for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Salvage" />
</jsp:include>
<div class="qnm-page qnm-hull-salvage">
  <h1>Hull Salvage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Salvage no</th>
      <th>Hull ref</th>
      <th>Reserve amount</th>
      <th>Lien flag</th>
      <th>Effective date</th>
      <th>Created ts</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullSalvageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.salvageNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullSalvage.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${hullSalvage.salvageNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-salvage.salvage-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullSalvage.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-salvage.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullSalvage.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-salvage.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullSalvage.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-salvage.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(hullSalvage.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${hullSalvage.netAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSalvage.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullSalvage.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-salvage.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(hullSalvage.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${hullSalvage.lienFlag == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSalvage.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullSalvage.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-salvage.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullSalvage.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-salvage.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(hullSalvage.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${hullSalvage.hullRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-salvage.hull-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSalvage.effectiveDate == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSalvage.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullSalvage.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-salvage.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSalvage.salvageNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSalvage.salvageNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullSalvage.ratePct == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSalvage.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullSalvage.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-salvage.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullSalvage.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-salvage.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullSalvage.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-salvage.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullSalvage.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-salvage.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSalvage.createdBy == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSalvage.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullSalvage.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-salvage.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullSalvage.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
