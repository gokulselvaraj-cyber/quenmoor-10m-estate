<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-retrocession-summary: liability retrocession for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Retrocession" />
</jsp:include>
<div class="qnm-page qnm-liability-retrocession">
  <h1>Liability Retrocession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Retrocession no</th>
      <th>Liability ref</th>
      <th>Container count</th>
      <th>Sum insured</th>
      <th>Insured name</th>
      <th>Gross amount</th>
      <th>Cargo class</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityRetrocessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.retrocessionNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${liabilityRetrocession.grossAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityRetrocession.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityRetrocession.containerCount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityRetrocession.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(liabilityRetrocession.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="retrocessionNo">Retrocession no</label>
    <input type="text" id="retrocessionNo" name="retrocessionNo" value="${fn:escapeXml(liabilityRetrocession.retrocessionNo)}" />
    <span class="hint"><fmt:message key="hint.retrocession-no" /></span>
  </div>
  <c:if test="${liabilityRetrocession.retrocessionNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-retrocession.retrocession-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(liabilityRetrocession.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${liabilityRetrocession.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-retrocession.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityRetrocession.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-retrocession.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityRetrocession.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-retrocession.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityRetrocession.insuredName == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityRetrocession.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityRetrocession.quantity gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-retrocession.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(liabilityRetrocession.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${liabilityRetrocession.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-retrocession.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(liabilityRetrocession.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="retrocessionNo">Retrocession no</label>
    <input type="text" id="retrocessionNo" name="retrocessionNo" value="${fn:escapeXml(liabilityRetrocession.retrocessionNo)}" />
    <span class="hint"><fmt:message key="hint.retrocession-no" /></span>
  </div>
  <c:if test="${liabilityRetrocession.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-retrocession.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityRetrocession.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-retrocession.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityRetrocession.createdBy == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityRetrocession.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityRetrocession.liabilityRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-retrocession.liability-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
