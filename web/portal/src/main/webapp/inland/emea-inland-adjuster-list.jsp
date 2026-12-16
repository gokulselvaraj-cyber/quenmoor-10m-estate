<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-inland-adjuster-list: emea inland adjuster once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Inland Adjuster" />
</jsp:include>
<div class="qnm-page qnm-emea-inland-adjuster">
  <h1>Emea Inland Adjuster</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Adjuster no</th>
      <th>Inland ref</th>
      <th>Updated ts</th>
      <th>Voyage ref</th>
      <th>Expiry date</th>
      <th>Vessel name</th>
      <th>Line count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaInlandAdjusterList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.adjusterNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(emeaInlandAdjuster.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandAdjuster.netAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAdjuster.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaInlandAdjuster.inlandRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAdjuster.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaInlandAdjuster.updatedTs == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAdjuster.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandAdjuster.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-adjuster.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandAdjuster.inlandRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-adjuster.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandAdjuster.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-adjuster.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="adjusterNo">Adjuster no</label>
    <input type="text" id="adjusterNo" name="adjusterNo" value="${fn:escapeXml(emeaInlandAdjuster.adjusterNo)}" />
    <span class="hint"><fmt:message key="hint.adjuster-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandAdjuster.netAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAdjuster.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaInlandAdjuster.voyageRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAdjuster.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="adjusterNo">Adjuster no</label>
    <input type="text" id="adjusterNo" name="adjusterNo" value="${fn:escapeXml(emeaInlandAdjuster.adjusterNo)}" />
    <span class="hint"><fmt:message key="hint.adjuster-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandAdjuster.voyageRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAdjuster.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandAdjuster.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-adjuster.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandAdjuster.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-adjuster.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandAdjuster.inlandRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAdjuster.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaInlandAdjuster.voyageRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAdjuster.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaInlandAdjuster.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandAdjuster.voyageRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAdjuster.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaInlandAdjuster.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${emeaInlandAdjuster.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-adjuster.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandAdjuster.adjusterNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAdjuster.adjusterNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(emeaInlandAdjuster.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(emeaInlandAdjuster.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandAdjuster.lineCount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAdjuster.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(emeaInlandAdjuster.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
